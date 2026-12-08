#include "../pavic_gui_2024/cpuProcessor.h"

#include <vector>
#include <iostream>
#include <cstdlib>
#include <random>
void require(bool ok,const char* message){ if(!ok){std::cerr<<message<<'\n';std::exit(1);} }
int main(){
    double ms=0; char err[1024]={};
    unsigned char yellow[]={0,255,255,77}, out[4]={};
    require(cpuApply(yellow,out,1,1,0,1,&ms,err,sizeof(err))==0,err);
    require(out[0]==205 && out[1]==255 && out[2]==255 && out[3]==77,"sepia known pixel");
    require(cpuApply(yellow,out,1,1,1,4,&ms,err,sizeof(err))==0,err);
    require(out[0]==255 && out[1]==0 && out[2]==0 && out[3]==77,"negative known pixel");
    require(cpuApply(yellow,out,1,1,2,1,&ms,err,sizeof(err))==0,err);
    require(out[0]==225 && out[1]==225 && out[2]==225 && out[3]==77,"gray known pixel");
    unsigned char two[]={0,0,0,70,100,200,250,80}, blur[8]={};
    require(cpuApply(two,blur,2,1,3,2,&ms,err,sizeof(err))==0,err);
    require(blur[0]==50 && blur[1]==100 && blur[2]==125 && blur[3]==70 && blur[4]==50 && blur[5]==100 && blur[6]==125 && blur[7]==80,"blur boundary and alpha");
    std::mt19937 rng(42);
    for(auto shape: {std::pair<int,int>{1,1},{3,7},{257,259},{1024,768}}){
        int w=shape.first,h=shape.second; size_t n=static_cast<size_t>(w)*h*4;
        std::vector<unsigned char> in(n), a(n), b(n);
        for(auto& v:in)v=static_cast<unsigned char>(rng()%256);
        for(int f=0;f<4;++f){
            require(cpuApply(in.data(),a.data(),w,h,f,1,&ms,err,sizeof(err))==0,err);
            for(unsigned workers:{2u,3u,8u}){
                require(cpuApply(in.data(),b.data(),w,h,f,workers,&ms,err,sizeof(err))==0,err);
                require(a==b,"single/multi mismatch");
            }
            for(size_t i=3;i<n;i+=4)require(a[i]==in[i],"alpha mismatch");
        }
    }
    // Testa tambem a sequencia de tres filtros com dimensoes impares.
    int w=9,h=7;
    std::vector<unsigned char> input(w*h*4), a1(w*h*4), a2(w*h*4), a3(w*h*4), b1(w*h*4), b2(w*h*4), b3(w*h*4);
    for(size_t i=0;i<input.size();++i) input[i]=static_cast<unsigned char>(i%251);
    require(cpuApply(input.data(),a1.data(),w,h,2,1,&ms,err,sizeof(err))==0,err);
    require(cpuApply(a1.data(),a2.data(),w,h,1,1,&ms,err,sizeof(err))==0,err);
    require(cpuApply(a2.data(),a3.data(),w,h,3,1,&ms,err,sizeof(err))==0,err);
    require(cpuApply(input.data(),b1.data(),w,h,2,8,&ms,err,sizeof(err))==0,err);
    require(cpuApply(b1.data(),b2.data(),w,h,1,8,&ms,err,sizeof(err))==0,err);
    require(cpuApply(b2.data(),b3.data(),w,h,3,8,&ms,err,sizeof(err))==0,err);
    require(a3==b3,"pipeline mismatch");
    require(cpuApply(yellow,out,0,1,0,1,&ms,err,sizeof(err))!=0,"invalid dimensions accepted");
    require(cpuApply(yellow,out,1,1,99,1,&ms,err,sizeof(err))!=0,"invalid filter accepted");
    std::cout<<"PASS: known RGB pixels, blur boundary, alpha, invalid input, four filters, four sizes, 1/2/3/8 threads; three-filter pipeline.\n";
}
