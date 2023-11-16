
#ifndef proc
#define proc
#include"processor.h"
#include<iterator>
#include<fstream>
#include<limits>
#endif
Processor::Processor(){}
void Processor::write_solution(InstanceVector* iv,std::string path){
    float c_sum_final;

float c_sum;
std::vector<Instance*> vec=iv->get_instances_from_file(path);
std::vector<Instance*> vec_in;

Instance *starter=vec[0];
    if(starter->get_begin_min()==0){
        starter->set_begin(0);
    }
    else{
        starter->set_begin(starter->get_begin_min());
        
    }
        starter->set_end(starter->get_begin()+starter->get_duration());
vec_in.push_back(starter);
for(int i=0;i<vec.size()-1;i++){
        Instance*best_next=nullptr;

    float best_time=1999999999999999;
    float best_sum=19999999999999999;
    // std::cout<<"In Ivec"<<std::endl;
    Instance* current=vec_in[i];

    for (int j=1;j<vec.size();j++){


        Instance* j_inst=nullptr;
        for(auto ref:vec){
            if(ref->get_id()==j) j_inst=ref;
        }
        
        if(j_inst==nullptr) std::cout<<"CRITICAL"<<std::endl;
        std::cout<<j_inst->get_id()<<std::endl;
              if(current->get_reload_time(j)<best_time&&!(std::find(vec_in.begin(),vec_in.end(),j_inst)!=vec_in.end()))
            {
                
            best_sum=j_inst->get_begin_min()+current->get_reload_time(j);
            best_time=current->get_reload_time(j);
            best_next=j_inst;
            
            }
            
        }
        std::cout<<"Best:time " <<best_time<<"For"<<best_next->get_id()<<std::endl;    
        if(current->get_end()+current->get_reload_time(best_next->get_id())<best_next->get_begin_min()){
            best_next->set_begin(best_next->get_begin_min());
        }
        else{
            best_next->set_begin(current->get_end()+current->get_reload_time(best_next->get_id()));
        }
        best_next->set_end(best_next->get_begin()+best_next->get_duration());
        vec_in.insert(vec_in.begin()+i+1,best_next);
         std::cout<< i<<" Pushed best"<<std::endl;
    }

int idx=0;
std::cout<<"Finished Scheduling"<<std::endl;
for (auto &f:vec_in){
 std::cout<<f->get_end()<<std::endl;
    c_sum+=f->get_end();
}
// std::cout<<"C_SUM"<<c_sum<<std::endl;
std::stringstream ss;
ss<<path;
std::string outstr;
std::vector<std::string> strv;
while(getline(ss,outstr,'_')){
    strv.push_back(outstr);
}

std::stringstream out_name;
out_name<<"output_148093_"<<strv[1]<<"_"<<strv[2];
std::fstream outp(out_name.str(),std::ios::out);
outp<<std::fixed<<c_sum<<std::endl;
for(auto &f:vec_in){
    std::cout<<"printedline\n";
    outp<<f->get_id()+1<<" ";
}
outp<<std::endl;

}
