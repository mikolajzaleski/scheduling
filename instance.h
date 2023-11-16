#ifndef VEC
#define VEC
#include<vector>
#endif
#include<string>
#include<map>
#include<memory>
#include <fstream>
#include<iostream>
#include<regex>
#include<sstream>
class Instance {
    private:
        float begin_min;
        float begin;
        float end;
        float duration;
        std::map<int,float> reload_map;
        int id;

    
    public:
        Instance(){};
        Instance(int id, std::map<int,float> reload_map,float min_start,float duration);
        float get_finish_time();
        float get_duration();
        float get_end();
        void set_end(float end);
        void set_begin(float begin);
        float get_reload_time(int to_id);
        float get_begin_min();
        float get_begin();
        int get_id();
};class InstanceVector{
    public:
        std::vector<Instance*> get_instances_from_file(std::string path);
        InstanceVector(std::string path);
    private:
        std::vector<std::unique_ptr<std::vector<std::unique_ptr<Instance>>>> _iVC;
        int num_instances;

};