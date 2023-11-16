#include"instance.h"
int Instance::get_id(){
    return id;
}
float Instance::get_duration(){
    return duration;
}
float Instance::get_end(){
    return end;
}
float Instance::get_finish_time(){
    return end;
}
float Instance::get_begin(){
    return begin;
}
float Instance::get_reload_time(int id){
    return reload_map[id];
}
void Instance::set_end(float end){
    this->end=end;
}
void Instance::set_begin(float begin){
    this->begin=begin;
}
float Instance::get_begin_min(){
    return begin_min;
}
Instance::Instance(int id, std::map<int,float> reload_map,float min_start,float duration){
    this->id=id;
    this->reload_map=reload_map;
    this->begin_min=min_start;
    this->duration=duration;
}
InstanceVector::InstanceVector(std::string path){
    std::fstream input(path,std::ios::in);
    std::string number;
    std::getline(input,number);
    input.close();
    this->num_instances=stoi(number);
  

}
std::vector<Instance*> InstanceVector::get_instances_from_file(std::string path){
;
int vec_ind=_iVC.size();
_iVC.push_back(std::unique_ptr<std::vector<std::unique_ptr<Instance>>>(new std::vector<std::unique_ptr<Instance>>));

std::fstream input(path,std::ios::in);
std::vector<float> duration_vector;
std::vector<float> beginT_v;
std::string s_null;
std::getline(input,s_null);
for (int i=0;i<this->num_instances;i++){
    std::string temp;
    std::getline(input,temp);
    std::stringstream ss;
    ss<<temp;
    std::string temp_temp;
    float min_begin;
    float duration;
    std::vector<float> tempv;
    while(getline(ss,temp_temp,' ')){
        tempv.push_back(std::stof(temp_temp));
    }
    min_begin=tempv[1];
    duration=tempv[0];
    duration_vector.push_back(duration);
    beginT_v.push_back(min_begin);
}
    for (int i=0;i<this->num_instances;i++){
    std::map<int,float> reload;
      std::string temp;
    std::getline(input,temp);
    std::stringstream ss;
    ss<<temp;
    std::string temp_temp;

    std::vector<float> tempv;
    while(getline(ss,temp_temp,' ')){
        tempv.push_back(std::stof(temp_temp));
    }
    for(int j=0;j<this->num_instances;j++){
        reload[j]=tempv[j];
    
    }
      _iVC[vec_ind]->push_back(std::unique_ptr<Instance>(new Instance(i,reload,beginT_v[i],duration_vector[i])));
    }
  
input.close();
std::vector<Instance*> out;
std::vector<std::unique_ptr<Instance>>* vec=_iVC[vec_ind].get();
for(int k=0;k<_iVC[vec_ind]->size();k++){
    out.push_back((vec->at(k).get()));
}
return out;
}