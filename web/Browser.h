#pragma once
// Browser subset of the fixed-function API actually used by Nimbus.
// Vertices are transformed in C++ and sent to WebGL in indexed batches.
#include <cmath>
#include <cstdlib>
#include <vector>
using GLfloat=float;
using GLenum=unsigned;
using GLuint=unsigned;
enum : unsigned {
 GL_MODELVIEW, GL_PROJECTION, GL_TEXTURE, GL_LINES, GL_LINE_LOOP, GL_TRIANGLES,
 GL_QUADS, GL_POLYGON, GL_QUAD_STRIP, GL_LIGHTING, GL_LIGHT0, GL_LIGHT1, GL_LIGHT2,
 GL_LIGHT3, GL_LIGHT4, GL_TEXTURE_2D, GL_FOG, GL_BLEND, GL_DEPTH_TEST, GL_NORMALIZE,
 GL_COLOR_MATERIAL, GL_FRONT, GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, GL_AMBIENT,
 GL_DIFFUSE, GL_SPECULAR, GL_EMISSION, GL_SHININESS, GL_POSITION, GL_CONSTANT_ATTENUATION,
 GL_LINEAR_ATTENUATION, GL_QUADRATIC_ATTENUATION, GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE,
 GL_REPLACE, GL_MODULATE, GL_TEXTURE_WRAP_S, GL_TEXTURE_WRAP_T, GL_CLAMP, GL_REPEAT,
 GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER, GL_LINEAR, GL_LINEAR_MIPMAP_LINEAR,
 GL_FOG_MODE, GL_FOG_START, GL_FOG_END, GL_FOG_COLOR, GL_SMOOTH, GL_SRC_ALPHA,
 GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_COLOR_BUFFER_BIT, GL_DEPTH_BUFFER_BIT,
 GLU_INSIDE, GLU_SMOOTH, GLUT_ELAPSED_TIME
};
constexpr int GLUT_KEY_LEFT=37, GLUT_KEY_UP=38, GLUT_KEY_RIGHT=39, GLUT_KEY_DOWN=40;
constexpr bool GL_TRUE=true, GL_FALSE=false;
namespace web {
struct V {float x=0,y=0,z=0;};
inline V operator+(V a,V b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
inline V operator*(V a,float f){return {a.x*f,a.y*f,a.z*f};}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V unit(V a){float n=dot(a,a);return n>1e-18f?a*(1/std::sqrt(n)):V{};}
struct Matrix {
    V x{1,0,0},y{0,1,0},z{0,0,1},p{};
    V dir(V v)const{return x*v.x+y*v.y+z*v.z;}
    V point(V v)const{return dir(v)+p;}
    V normal(V v)const{
        return unit(x*(v.x/(dot(x,x)+1e-20f))+y*(v.y/(dot(y,y)+1e-20f))+z*(v.z/(dot(z,z)+1e-20f)));
    }
};
struct Vertex {V p; float u,v; unsigned color,normal,flags;};
struct Batch {unsigned first,count,mode;};
static_assert(sizeof(Vertex)==32 && sizeof(Batch)==12);
inline std::vector<Vertex> vertices;
inline std::vector<unsigned> elements;
inline std::vector<Batch> draws;
inline Matrix m[3];
inline std::vector<Matrix> stack[3];
inline unsigned mat=0,kind=0,first=0,tex=0,clamp[64]={};
inline bool enabled[64]={},depth=true,replaceTex=false,additive=false;
inline float uv[2]={},frustum[4]={},light[5][4]={};
inline V normal{0,0,1},color{1,1,1},emission{};
inline float alpha=1,spec=0;
inline int elapsed=0;
inline unsigned channel(float x){return x<=0?0u:x>=1?255u:unsigned(255*x+0.5f);}
inline unsigned pack(V v,float a){return channel(v.x)|(channel(v.y)<<8)|(channel(v.z)<<16)|(channel(a)<<24);}
inline void finish(){}
}
inline void glMatrixMode(unsigned n){web::mat=n;}
inline void glPushMatrix(){using namespace web;stack[mat].push_back(m[mat]);}
inline void glPopMatrix(){using namespace web;m[mat]=stack[mat].back();stack[mat].pop_back();}
inline void glLoadIdentity(){web::m[web::mat]={};}
inline void glTranslatef(float x,float y,float z){auto& a=web::m[web::mat];a.p=a.point({x,y,z});}
inline void glScalef(float x,float y,float z){auto& a=web::m[web::mat];a.x=a.x*x;a.y=a.y*y;a.z=a.z*z;}
inline void glRotatef(float angle,float x,float y,float z){
 using namespace web;
 auto& a=m[mat];Matrix old=a;V axis=unit({x,y,z});
 float r=angle*.01745329252f,c=std::cos(r),s=std::sin(r);
 auto rot=[&](V v){return old.dir(v*c+cross(axis,v)*s+axis*(dot(axis,v)*(1-c)));};
 a.x=rot({1,0,0});a.y=rot({0,1,0});a.z=rot({0,0,1});
}
inline void gluLookAt(float x,float y,float z,float tx,float ty,float tz,float ux,float uy,float uz){
 using namespace web;
 V back=unit({x-tx,y-ty,z-tz}),right=unit(cross({ux,uy,uz},back)),up=cross(back,right);
 m[0]={{right.x,up.x,back.x},{right.y,up.y,back.y},{right.z,up.z,back.z},{}};
 glTranslatef(-x,-y,-z);
}
inline void gluPerspective(float angle,float aspect,float n,float f){
 auto p=web::frustum;p[1]=1/std::tan(angle*.00872664626f);p[0]=p[1]/aspect;
 p[2]=(f+n)/(n-f);p[3]=2*f*n/(n-f);
}
inline void glEnable(unsigned n){web::enabled[n]=true;}
inline void glDisable(unsigned n){web::enabled[n]=false;}
inline void glDepthMask(bool v){web::depth=v;}
inline void glBlendFunc(unsigned,unsigned dst){web::additive=dst==GL_ONE;}
inline void glBindTexture(unsigned,unsigned t){web::tex=t;}
inline void glTexParameteri(unsigned,unsigned name,unsigned v){
 if(v==GL_CLAMP)web::clamp[web::tex]|=name==GL_TEXTURE_WRAP_S?1:2;
}
inline void glTexEnvi(unsigned,unsigned,unsigned v){web::replaceTex=v==GL_REPLACE;}
inline void glTexCoord2f(float s,float t){web::uv[0]=s;web::uv[1]=t;}
inline void glColor4f(float r,float g,float b,float a){web::color={r,g,b};web::alpha=a;}
inline void glColor3f(float r,float g,float b){glColor4f(r,g,b,1);}
inline void glNormal3f(float x,float y,float z){web::normal={x,y,z};}
inline void glMaterialfv(unsigned,unsigned k,const float* v){
 if(k==GL_EMISSION)web::emission={v[0],v[1],v[2]};
 if(k==GL_SPECULAR)web::spec=v[0];
}
inline void glLightfv(unsigned id,unsigned k,const float* v){
 if(k!=GL_POSITION)return;
 auto p=web::m[0].point({v[0],v[1],v[2]});auto a=web::light[id-GL_LIGHT0];
 a[0]=p.x;a[1]=p.y;a[2]=p.z;a[3]=1;
}
inline void glClear(unsigned){
 using namespace web;vertices.clear();elements.clear();draws.clear();
 // Do not inherit the last animated object's attributes on the next frame.
 normal={0,0,1};color={1,1,1};emission={};alpha=1;spec=0;
 uv[0]=uv[1]=0;tex=0;replaceTex=false;depth=true;additive=false;
 enabled[GL_BLEND]=false;
 for(auto& l:light)l[3]=0;
}
inline void glBegin(unsigned k){web::kind=k;web::first=unsigned(web::vertices.size());}
inline void glVertex3f(float x,float y,float z){
 using namespace web;
 const auto t=enabled[GL_TEXTURE_2D]?tex:0u;
 const auto flags=t|(enabled[GL_LIGHTING]?64u:0u)|(enabled[GL_FOG]?128u:0u)|
                  (replaceTex?256u:0u)|(clamp[t]<<9);
 auto n=m[0].normal(normal);
 vertices.push_back({m[0].point({x,y,z}),uv[0]+m[2].p.x,uv[1]+m[2].p.y,
    pack(color+emission,alpha),pack(n*.5f+V{.5f,.5f,.5f},spec),flags});
}
inline void glEnd(){
 using namespace web;
 const unsigned stop=unsigned(vertices.size()),base=unsigned(elements.size());
 auto tri=[](unsigned a,unsigned b,unsigned c){elements.push_back(a);elements.push_back(b);elements.push_back(c);};
 switch(kind){
 case GL_QUADS:for(unsigned i=first;i+3<stop;i+=4){tri(i,i+1,i+2);tri(i,i+2,i+3);}break;
 case GL_QUAD_STRIP:for(unsigned i=first;i+3<stop;i+=2){tri(i,i+1,i+2);tri(i+1,i+3,i+2);}break;
 case GL_POLYGON:for(unsigned i=first+2;i<stop;i++)tri(first,i-1,i);break;
 case GL_LINE_LOOP:for(unsigned i=first;i<stop;i++){elements.push_back(i);elements.push_back(i+1==stop?first:i+1);}break;
 default:for(unsigned i=first;i<stop;i++)elements.push_back(i);
 }
 unsigned mode=((kind==GL_LINES||kind==GL_LINE_LOOP)?1u:0u)|(depth?2u:0u)|
               (enabled[GL_BLEND]?(additive?8u:4u):0u);
 if(draws.empty()||draws.back().mode!=mode)draws.push_back({base,0,mode});
 draws.back().count+=unsigned(elements.size())-base;
}
// The shader uses the game's fixed fog range, light attenuation and smooth shading.
inline void glLightf(unsigned,unsigned,float){}
inline void glMaterialf(unsigned,unsigned,float){}
inline void glFogf(unsigned,float){}
inline void glFogi(unsigned,unsigned){}
inline void glFogfv(unsigned,const float*){}
inline void glShadeModel(unsigned){}
inline void glColorMaterial(unsigned,unsigned){}
inline void glViewport(int,int,int,int){}
inline void glLineWidth(float){}
inline void glClearColor(float,float,float,float){}
inline int glutGet(int){return web::elapsed;}
inline void glutPostRedisplay(){}

// The desktop GLU and GLUT primitives used by the scene.
struct GLUquadric {bool textured=false,inside=false;};
inline GLUquadric* gluNewQuadric(){return new GLUquadric;}
inline void gluDeleteQuadric(GLUquadric* q){delete q;}
inline void gluQuadricTexture(GLUquadric* q,bool on){q->textured=on;}
inline void gluQuadricOrientation(GLUquadric* q,unsigned mode){q->inside=mode==GLU_INSIDE;}
inline void gluQuadricNormals(GLUquadric*,unsigned){}
inline void gluCylinder(GLUquadric* q,float a,float b,float height,int slices,int){
 glBegin(GL_QUAD_STRIP);
 for(int j=0;j<=slices;j++){
    float u=float(j)/slices,t=6.2831853f*u,x=std::sin(t),y=std::cos(t);
    glNormal3f(x,y,(a-b)/height);
    if(q->textured)glTexCoord2f(u,0);
    glVertex3f(a*x,a*y,0);
    if(q->textured)glTexCoord2f(u,1);
    glVertex3f(b*x,b*y,height);
 }
 glEnd();
}
inline void gluDisk(GLUquadric* q,float inner,float outer,int slices,int){
 glBegin(GL_QUAD_STRIP);glNormal3f(0,0,1);
 for(int j=0;j<=slices;j++){
    float t=6.2831853f*j/slices,x=std::cos(t),y=std::sin(t);
    for(float r:{inner,outer}){
        if(q->textured)glTexCoord2f(.5f+.5f*x*r/outer,.5f+.5f*y*r/outer);
        glVertex3f(x*r,y*r,0);
    }
 }
 glEnd();
}
inline void gluSphere(GLUquadric* q,float r,int slices,int rings){
 if(slices>64)slices=64;
 if(rings>32)rings=32;
 for(int i=0;i<rings;i++){
    glBegin(GL_QUAD_STRIP);
    for(int j=0;j<=slices;j++){
        float u=float(j)/slices,a=u*6.2831853f;
        for(int k=0;k<2;k++){
            float v=float(i+k)/rings,b=(v-.5f)*3.14159265f;
            float x=std::sin(a)*std::cos(b),y=std::cos(a)*std::cos(b),z=std::sin(b);
            float sign=q->inside?-1.f:1.f;
            glNormal3f(sign*x,sign*y,sign*z);
            if(q->textured)glTexCoord2f(u,v);
            glVertex3f(x*r,y*r,z*r);
        }
    }
    glEnd();
 }
}
inline void glutSolidSphere(float r,int slices,int rings){GLUquadric q;gluSphere(&q,r,slices,rings);}
inline void glutSolidCone(float r,float h,int n,int m){GLUquadric q;gluCylinder(&q,r,0,h,n,m);gluDisk(&q,0,r,n,1);}
inline void glutSolidCube(float size){
 using namespace web;
 for(V n:{V{1,0,0},V{-1,0,0},V{0,1,0},V{0,-1,0},V{0,0,1},V{0,0,-1}}){
    V a=n.x?V{0,1,0}:V{1,0,0},b=cross(n,a);
    glNormal3f(n.x,n.y,n.z);glBegin(GL_QUADS);
    for(int i=0;i<4;i++){
        V p=(n+a*((i==1||i==2)?1.f:-1.f)+b*(i<2?-1.f:1.f))*(size*.5f);
        glVertex3f(p.x,p.y,p.z);
    }
    glEnd();
 }
}
inline void glutWireTorus(float r,float R,int sides,int rings){
 // Keep the silhouette while reducing the wire density for small hoops.
 if(sides>12)sides=12;
 for(int axis=0;axis<2;axis++)for(int i=0;i<(axis?rings:sides);i++){
    glBegin(GL_LINE_LOOP);
    for(int j=0;j<(axis?sides:rings);j++){
        float a=6.2831853f*(axis?i:j)/rings,b=6.2831853f*(axis?j:i)/sides;
        float x=std::cos(a),y=std::sin(a),z=std::cos(b);
        glNormal3f(x*z,y*z,std::sin(b));
        glVertex3f(x*(R+r*z),y*(R+r*z),r*std::sin(b));
    }
    glEnd();
 }
}
