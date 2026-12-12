// Host stress test of QueueSource (order, record format and content under back-pressure with a slow consumer).
// Build and run on Linux, no Android needed (add -fsanitize=thread or address for the sanitizer runs):
//   g++ -std=c++20 -O2 -I android/armsx2gs -I native android/armsx2gs/tests/gt4gs_queue_stress.cpp \
//       android/armsx2gs/gt4gs_queue.cpp -o queue_stress -lpthread && ./queue_stress
#include "gt4gs_queue.h"
#include <thread>
#include <cstdio>
#include <cstdlib>
using namespace gt4gs;
int main(){
  QueueSource q("T");
  const int N=60000; uint64_t sumP=0,sumC=0; bool bad=false;
  std::thread cons([&]{
    Record r; uint64_t expect=0; int n=0;
    for(;;){
      auto res=q.Next(r,nullptr);
      if(res!=Source::NextResult::Record) break;
      if(r.sequence!=++expect) bad=true;
      if(r.type==(uint16_t)gs_stream::RecordType::gif){
        auto*h=(const gs_stream::GifPayload*)r.payload;
        if(h->bytes+sizeof(*h)!=r.payload_bytes) bad=true;
        for(uint32_t i=0;i<h->bytes;i++) sumC+=r.payload[sizeof(*h)+i];
        if(h->path!=1+(n%3)) bad=true; n++;
      } else if(r.type==(uint16_t)gs_stream::RecordType::vsync) q.CompleteVsync();
      q.Release();
      if(n%5000==0) std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
  });
  srand(1); std::vector<uint8_t> buf(300000);
  for(int i=0;i<N;i++){
    uint32_t b=16*(1+rand()%(i%500==0?18000:200));
    for(uint32_t k=0;k<b;k++){buf[k]=rand();sumP+=buf[k];}
    q.PushGif(1+(i%3),buf.data(),b);
    if(i%97==0) q.PushVsync(i&1);
  }
  q.PushShutdown(); cons.join();
  printf("%s sums %s\n",bad?"ORDER/FORMAT BAD":"order ok",sumP==sumC?"match":"MISMATCH");
  return bad||sumP!=sumC;
}
