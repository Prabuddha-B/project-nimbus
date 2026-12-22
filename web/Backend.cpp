#include "Browser.h"
#include "Game.h"
#include "Camera.h"
#include "Forest.h"
#include "Controls.h"
void display();
void init();
void reshape(int,int);

extern "C" {
void startGame(){init();initForest();}
int state(int field){
    switch(field){
    case 1:return cameraMode;
    case 2:return lightingEnabled;
    case 3:return int(playerZ*1000);
    default:return gameState;
    }
}
void key(int code,int down){
    if(code>=37 && code<=40){
        if(down)specialKeys(code,0,0);
        else specialKeysUp(code,0,0);
    }else if(down)keyboard(static_cast<unsigned char>(code),0,0);
}
void frame(int ms,int width,int height){
    web::elapsed+=ms;
    advanceGame(static_cast<unsigned>(ms));
    reshape(width,height);
    display();
}
const void* verts(){return web::vertices.data();}
int vertexBytes(){return int(web::vertices.size()*sizeof(web::Vertex));}
const void* indices(){return web::elements.data();}
int indexCount(){return int(web::elements.size());}
const void* batches(){return web::draws.data();}
int batchCount(){return int(web::draws.size());}
const float* projection(){return web::frustum;}
const float* lights(){return &web::light[0][0];}
}
