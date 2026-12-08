#include "../pavic_gui_2024/cpuProcessor.h"
#include "../pavic_gui_2024/CudaProcessor.h"
#include <iostream>
#include <vector>
#include <random>
#include <utility>
int main(){
    char error[1024]={},name[256]={}; double cpu=0,gpu=0; float kernel=0;

    if(cudaPrepare(name,sizeof(name),error,sizeof(error))){ std::cerr<<error<<'\n'; return 2; }

    std::cout<<"GPU: "<<name<<'\n';

    std::mt19937 gen(123);

    for(auto shape:{std::pair<int,int>{1,1},{3,7},{257,259},{1024,768}}){

        int w=shape.first,h=shape.second; size_t n=static_cast<size_t>(w)*h*4;

        std::vector<unsigned char> input(n),a(n),b(n);

        for(auto& p:input)p=static_cast<unsigned char>(gen()%256);

        for(int f=0;f<4;++f){
            if(cpuApply(input.data(),a.data(),w,h,f,1,&cpu,error,sizeof(error)) ||
               cudaApply(input.data(),b.data(),w,h,f,&gpu,&kernel,error,sizeof(error))){std::cerr<<error<<'\n';return 1;}
            if(a!=b){std::cerr<<"Mismatch filter "<<f<<" size "<<w<<"x"<<h<<'\n';return 1;}
        }
    }
    std::cout<<"PASS: CPU/GPU equality for four filters and four sizes.\n";
}
