#pragma once
#include <algorithm>
#include <set>
#include <string>
#include <string_view>
#include <vector>



const static inline bool  enableDebug = ((std::getenv("DEBUG") != nullptr) || true);



class Instance
{
public:


    vk::Instance CreateInstance();
    void SetLayers(const char* layer);

private:
    std::vector<const char*> GLFWGetRequiredExtension();

    bool supported(std::vector<const char*>& extensions, std::vector<const char*>& layers);



    bool checkforlayerSupport(std::vector<const char*>& extensions);

private:
    std::vector<const char*> layers;

};
