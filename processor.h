#ifndef VEC
#define VEC
#include<vector>
#endif
#include<memory>
#ifndef instance
#define instance
#include"instance.h"
#endif
#include<map>
class Processor{
    public:
        Processor();
        void write_solution(InstanceVector* instanceVector,std::string path);
    private:
        std::vector<Instance*> instances;
        std::map<int,float> end_times;
        int c_sum;
        std::vector<std::unique_ptr<std::vector<std::unique_ptr<Instance>>>> _iVContainer;
        
};