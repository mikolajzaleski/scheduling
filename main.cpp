#ifndef VEC
#define VEC
#include<vector>
#endif
#include<cstdio>
#include<map>
#include<iostream>
#ifndef proc
#define proc
#include"processor.h"
#endif
#ifndef instance
#define instance
#include"instance.h"
#endif
#include<time.h>
int main(int argc,char**argv){
clock_t start,end;
double cputimeused;
start=clock();
InstanceVector* iv=new InstanceVector(std::string(argv[1]));
Processor proces=Processor();
proces.write_solution(iv,std::string(argv[1]));
delete iv;
end=clock();
std::cout<<"Took "<<(double)(end-start)/CLOCKS_PER_SEC<<" seconds to schedule"<<std::endl;
}