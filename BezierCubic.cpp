/*
SECV3113 Assignment 1 - Spline and Bezier Curves
*/          

#include <GLFW/glfw3.h>
#include <cmath>
#include <cstdio>

struct Point { float x, y; };
Point mix(Point a, Point b, float u) {
    return {(1-u)*a.x + u*b.x, (1-u)*a.y + u*b.y};
}
void vertex(Point p) { glVertex2f(p.x, p.y); }

struct Construction { Point a,b,c,d,e,p; };
Construction construct(const Point p[4], float u) {
    Construction k;
    k.a = mix(p[0],p[1],u); k.b = mix(p[1],p[2],u);
    k.c = mix(p[2],p[3],u);
    k.d = mix(k.a,k.b,u); k.e = mix(k.b,k.c,u);
    k.p = mix(k.d,k.e,u);
    return k;
}
Point calculateBezier(const Point p[4], float u) { return construct(p,u).p; }

void drawText(float x, float y, const char* text, float s=0.005f) {
    const float segments[9][4] = {
        {0,4,2,4},{2,4,2,2},{2,2,2,0},{0,0,2,0},
        {0,2,0,0},{0,4,0,2},{0,2,2,2},{0,4,2,0},{0,0,2,4}
    };
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for (; *text; ++text, x+=3*s) {
        unsigned mask=0;
        switch (*text) {
            case '0': mask=63; break; case '1': mask=6; break;
            case '2': mask=91; break; case '3': mask=79; break;
            case '4': mask=102; break; case '5': mask=109; break;
            case '6': mask=125; break; case '7': mask=7; break;
            case '8': mask=127; break; case '9': mask=111; break;
            case 'A': mask=119; break; case 'B': mask=124; break;
            case 'C': mask=57; break; case 'D': mask=94; break;
            case 'E': mask=121; break; case 'F': mask=113; break;
            case 'G': mask=61; break; case 'H': mask=118; break;
            case 'I': mask=6; break; case 'J': mask=30; break;
            case 'L': mask=56; break; case 'N': mask=54|128; break;
            case 'O': mask=63; break; case 'P': mask=115; break;
            case 'R': mask=115|128; break; case 'S': mask=109; break;
            case 'T': mask=1; break; case 'U': mask=62; break;
            case 'V': mask=48|256; break; case 'Y': mask=110; break;
            case '-': mask=64; break;
        }
        if (*text=='T') { glVertex2f(x+s,y); glVertex2f(x+s,y+4*s); }
        for (int i=0;i<9;++i) if (mask & (1u<<i)) {
            glVertex2f(x+s*segments[i][0],y+s*segments[i][1]);
            glVertex2f(x+s*segments[i][2],y+s*segments[i][3]);
        }
    }
    glEnd();
}
void drawCurve(const Point p[4], bool original) {
    if (original) { glColor3f(.55f,.55f,.55f); glLineWidth(2); glEnable(GL_LINE_STIPPLE); glLineStipple(1,0x00FF); }
    else { glColor3f(.10f,.30f,.85f); glLineWidth(3); }
    glBegin(GL_LINE_STRIP);
    for(int i=0;i<=100;++i) vertex(calculateBezier(p,i/100.0f));
    glEnd(); glDisable(GL_LINE_STIPPLE);
}
void drawPolygon(const Point p[4], bool original) {
    float shade=original?.80f:.48f;
    glColor3f(shade,shade,shade); glLineWidth(original?1:1.5f);
    glEnable(GL_LINE_STIPPLE); glLineStipple(1,0x00FF);
    glBegin(GL_LINE_STRIP); for(int i=0;i<4;++i) vertex(p[i]); glEnd();
    glDisable(GL_LINE_STIPPLE);
}
void drawControls(const Point p[4], bool original, int selected=-1) {
    if(original) glColor3f(.75f,.75f,.75f); else glColor3f(.85f,.10f,.10f);
    glPointSize(original?9:11);
    glBegin(GL_POINTS); for(int i=0;i<4;++i) vertex(p[i]); glEnd();
    if(!original && selected>=0) {
        glColor3f(.95f,.55f,.05f); glPointSize(15);
        glBegin(GL_POINTS); vertex(p[selected]); glEnd();
        glColor3f(.85f,.10f,.10f); glPointSize(9);
        glBegin(GL_POINTS); vertex(p[selected]); glEnd();
    }
}
void labelControls(const Point p[4], bool original, const Point current[4]) {
    if(original) glColor3f(.50f,.50f,.50f); else glColor3f(.70f,.05f,.05f);
    for(int i=0;i<4;++i) {
        if(original) {
            float dx=p[i].x-current[i].x, dy=p[i].y-current[i].y;
            if(dx*dx+dy*dy<.0025f) continue;
        }
        char name[4]; std::snprintf(name,sizeof(name),original?"O%d":"P%d",i);
        drawText(p[i].x+.018f,p[i].y+.018f,name,.007f);
    }
}
void drawConstruction(const Point p[4],float u) {
    Construction k=construct(p,u);
    glLineWidth(2); glPointSize(9);
    glColor3f(0,.65f,.8f);
    glBegin(GL_LINE_STRIP); vertex(k.a); vertex(k.b); vertex(k.c); glEnd();
    glBegin(GL_POINTS); vertex(k.a); vertex(k.b); vertex(k.c); glEnd();
    drawText(k.a.x+.018f,k.a.y-.035f,"A"); drawText(k.b.x+.018f,k.b.y-.035f,"B"); drawText(k.c.x+.018f,k.c.y-.035f,"C");
    glColor3f(.55f,.25f,.8f);
    glLineWidth(2);
    glBegin(GL_LINES); vertex(k.d); vertex(k.e); glEnd();
    glBegin(GL_POINTS); vertex(k.d); vertex(k.e); glEnd();
    drawText(k.d.x+.018f,k.d.y-.035f,"D"); drawText(k.e.x+.018f,k.e.y-.035f,"E");
    glColor3f(0,.6f,.2f); glPointSize(13);
    glBegin(GL_POINTS); vertex(k.p); glEnd();
    drawText(k.p.x+.018f,k.p.y-.045f,"P",.007f);
}
Point getMousePosition(GLFWwindow* window) {
    double x,y; int w,h;
    glfwGetCursorPos(window,&x,&y); glfwGetWindowSize(window,&w,&h);
    if(w<=0 || h<=0) return {0,0};
    return {-.2f+float(x/w)*1.4f,1.2f-float(y/h)*1.4f};
}
int findControlPoint(const Point p[4],Point mouse) {
    int best=-1; float bestDistance=.03f*.03f;
    for(int i=0;i<4;++i) {
        float dx=mouse.x-p[i].x,dy=mouse.y-p[i].y;
        float distance=dx*dx+dy*dy;
        if(distance<bestDistance) { best=i; bestDistance=distance; }
    }
    return best;
}
float clamp(float v,float lo,float hi) { return v<lo?lo:(v>hi?hi:v); }
bool pressedOnce(GLFWwindow* window,int key,bool& previous) {
    bool now=glfwGetKey(window,key)==GLFW_PRESS;
    bool result=now&&!previous; previous=now; return result;
}
int main() {
    if(!glfwInit()) { std::puts("GLFW initialization failed."); return 1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,1);
    glfwWindowHint(GLFW_RESIZABLE,GLFW_FALSE);
    GLFWwindow* window=glfwCreateWindow(800,800,"Cubic Bezier",nullptr,nullptr);
    if(!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window); glfwSwapInterval(1);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glOrtho(-.2,1.2,-.2,1.2,-1,1);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    const Point original[4]={{.10f,.15f},{.25f,.85f},{.75f,.85f},{.90f,.15f}};
    Point p[4]; for(int i=0;i<4;++i) p[i]=original[i];
    int selected=-1; bool mouseWasPressed=false,oWasPressed=false,dWasPressed=false;
    bool showOriginal=true,showConstruction=false;
    float u=.4f; Point offset={0,0};
    std::puts("Cubic Bezier: drag red points; R reset; O original; D construction; Esc exit.");
    std::puts("Keys 1-6: u = 0, .25, .4, .5, .75, 1. P0-P3 current, O0-O3 original.");
    std::puts("Blue=current curve; grey dashed=original; cyan=A/B/C; purple=D/E; green=P(u).");
    const float values[6]={0,.25f,.4f,.5f,.75f,1};
    while(!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        if(glfwGetKey(window,GLFW_KEY_ESCAPE)==GLFW_PRESS) glfwSetWindowShouldClose(window,true);
        Point mouse=getMousePosition(window);
        bool down=glfwGetMouseButton(window,GLFW_MOUSE_BUTTON_LEFT)==GLFW_PRESS;
        if(down&&!mouseWasPressed) {
            selected=findControlPoint(p,mouse);
            if(selected>=0) offset={p[selected].x-mouse.x,p[selected].y-mouse.y};
        }
        if(down&&selected>=0) {
            p[selected]={clamp(mouse.x+offset.x,-.15f,1.08f),clamp(mouse.y+offset.y,-.10f,1.04f)};
        }
        if(!down) selected=-1;
        mouseWasPressed=down;
        if(glfwGetKey(window,GLFW_KEY_R)==GLFW_PRESS) {
            for(int i=0;i<4;++i) p[i]=original[i];
            selected=-1; u=.4f;
        }
        if(pressedOnce(window,GLFW_KEY_O,oWasPressed)) showOriginal=!showOriginal;
        if(pressedOnce(window,GLFW_KEY_D,dWasPressed)) showConstruction=!showConstruction;
        for(int i=0;i<6;++i) if(glfwGetKey(window,GLFW_KEY_1+i)==GLFW_PRESS) { u=values[i]; showConstruction=true; }
        int w,h; glfwGetFramebufferSize(window,&w,&h); glViewport(0,0,w,h);
        glClearColor(1,1,1,1); glClear(GL_COLOR_BUFFER_BIT);
        if(showOriginal) { drawPolygon(original,true); drawCurve(original,true); drawControls(original,true); }
        drawPolygon(p,false); drawCurve(p,false);
        if(showConstruction) drawConstruction(p,u);
        drawControls(p,false,selected);
        if(showOriginal) labelControls(original,true,p);
        labelControls(p,false,p);
        Point q=calculateBezier(p,u);
        char title[256];
        std::snprintf(title,sizeof(title),"Cubic Bezier | u=%.2f P=(%.3f, %.3f) | R Reset | O Original | D Construction | 1-6 u",u,q.x,q.y);
        glfwSetWindowTitle(window,title);
        glfwSwapBuffers(window);
    }
    glfwDestroyWindow(window); glfwTerminate(); return 0;
}
