#include "Backend.cpp"
#include <cassert>
#include <cstdio>
void render(int ms){
 frame(ms,1200,800);
 assert(indexCount()>10000 && batchCount()>0);
 int count=0;
 for(auto b:web::draws){
    assert(b.first==unsigned(count));
    assert(b.count%((b.mode&1)?2:3)==0);
    count+=b.count;
 }
 assert(count==indexCount());
 for(auto n:web::elements)assert(n<web::vertices.size());
 for(auto& v:web::vertices){
    assert(std::isfinite(v.p.x)&&std::isfinite(v.p.y)&&std::isfinite(v.p.z));
    assert(std::isfinite(v.u)&&std::isfinite(v.v)&&(v.flags&63)<=37);
 }
 for(auto& stack:web::stack)assert(stack.empty());
}
int main(){
 startGame();render(0);
 std::printf("%d bytes, %d indices, %d batches\n",vertexBytes(),indexCount(),batchCount());
 assert(state(0)==0);key(13,1);key(38,1);
 for(int i=1;i<=3;i++){
    key('0'+i,1);render(34);
    assert(state(1)==i && state(3)<40000);
 }
 key(38,0);int night=state(2);key('z',1);render(16);assert(night!=state(2));
 snitchX=playerX;snitchZ=playerZ;render(34);assert(state(0)==2);
 key('r',1);render(16);assert(state(0)==0&&state(3)==40000);
 puts("Browser scene and game checks passed");
}
