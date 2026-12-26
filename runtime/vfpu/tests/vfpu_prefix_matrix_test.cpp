#include "vfpu.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>

#ifndef GT_REPO_ROOT
#define GT_REPO_ROOT "."
#endif

using namespace gt_vfpu;
static uint32_t rd32(const unsigned char*m,uint32_t a){a&=0x1ff;unsigned char b[4]={m[a],m[(a+1)&0x1ff],m[(a+2)&0x1ff],m[(a+3)&0x1ff]};return b[0]|(b[1]<<8)|(b[2]<<16)|(b[3]<<24);}
static void wr32(unsigned char*m,uint32_t a,uint32_t v){a&=0x1ff;for(int i=0;i<4;i++)m[(a+i)&0x1ff]=(unsigned char)(v>>(8*i));}
int main(){
 std::ifstream hf(GT_REPO_ROOT "/work/hw/vfpu/prefix_matrix_hw.txt"); if(!hf){perror("hw");return 2;}
 std::map<std::string,std::vector<unsigned char>> hw;
 std::string line;
 while(std::getline(hf,line)){
  if(line.rfind("END ",0)!=0) continue;
  auto p=line.substr(4).find(':');
  if(p==std::string::npos) continue;
  std::string id=line.substr(4,p);
  std::string rest=line.substr(4+p+1);
  std::vector<std::string> f; size_t st=0; while(true){auto q=rest.find(':',st); if(q==std::string::npos){f.push_back(rest.substr(st));break;} f.push_back(rest.substr(st,q-st)); st=q+1;}
  if(f.size()<6) continue;
  std::string hex=f[5]; std::vector<unsigned char> m(512);
  for(int i=0;i<512;i++){char b[3]={hex[2*i],hex[2*i+1],0};m[i]=(unsigned char)strtoul(b,nullptr,16);} hw[id]=m;
 }
 std::ifstream cf(GT_REPO_ROOT "/tools/hw/vfpu/cases/prefix_matrix.txt"); int bad=0;
 while(std::getline(cf,line)){
  if(line.empty()||line[0]=='#') continue;
  std::vector<std::string> f; size_t st=0; int nf=0;
  while(nf<10){auto q=line.find(':',st); if(q==std::string::npos){f.push_back(line.substr(st));break;} f.push_back(line.substr(st,q-st)); st=q+1; nf++;}
  if(f.size()<10) continue;
  std::string id=f[0]; int nw=atoi(f[2].c_str());
  std::vector<uint32_t> words; size_t st2=0; while(true){auto q=f[9].find(',',st2); std::string t=(q==std::string::npos)?f[9].substr(st2):f[9].substr(st2,q-st2); if(!t.empty()) words.push_back((uint32_t)strtoul(t.c_str(),nullptr,16)); if(q==std::string::npos)break; st2=q+1;}
  if((int)words.size()!=nw) {printf("bad words %s\n",id.c_str());continue;}
  unsigned char mem[512]; for(int i=0;i<512;i++) mem[i]=(unsigned char)(i*37+11);
  if(f[8].size()>1 && f[8]!="-"){ for(size_t i=0;i+1<f[8].size() && i/2<512;i+=2){char bb[3]={f[8][i],f[8][i+1],0}; mem[i/2]=(unsigned char)strtoul(bb,nullptr,16);} }
  State s; init_state(s); for(auto &r:s.reg) r=0;
  for(uint32_t w:words){
   uint32_t prime=w>>26;
   if(prime==0x36u||prime==0x3Eu){
    int base=(w>>21)&31; int imm=(int16_t)(w&0xffff); uint32_t addr=(base==16?0u:base==17?256u:0u)+imm;
    uint32_t field=((w>>16)&0x1Fu)|((w&1u)<<5u);
    for(uint32_t i=0;i<4;i++){uint32_t idx=vector_lane_index(field,4,i); if(prime==0x36u)s.reg[idx]=rd32(mem,addr+4*i); else wr32(mem,addr+4*i,s.reg[idx]);}
   } else {
    execute_register(s.reg,s.ctrl,w);
   }
  }
  auto it=hw.find(id); if(it==hw.end()){printf("no hw %s\n",id.c_str());continue;}
  int diffs=0; for(int i=0;i<512;i++) if(mem[i]!=it->second[i]) { if(diffs<8) printf("%s diff off %d got %02x want %02x\n",id.c_str(),i,mem[i],it->second[i]); diffs++; }
  if(diffs) {bad++; printf("%s: %d byte diffs\n",id.c_str(),diffs); for(int wi=0;wi<4;wi++) printf("  w%d sim=%08x hw=%08x\n",wi,rd32(mem,256+4*wi),rd32(it->second.data(),256+4*wi));} else printf("%s: PASS\n",id.c_str());
 }
 return bad?1:0;
}
