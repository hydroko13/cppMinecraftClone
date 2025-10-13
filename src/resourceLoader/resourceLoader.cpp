#define GLM_ENABLE_EXPERIMENTAL
#include <fstream>
#include <iostream>
#include <filesystem>
#include "resourceLoader.h"

// Class that helps get the path of a resource 

ResourceLoader::ResourceLoader(const char* resources_dir) {
    this->resources_dir = std::filesystem::path(resources_dir);


}

std::filesystem::path ResourceLoader::resourcePath(const char* resPath) {
    return (resources_dir / std::filesystem::path(resPath)); 


}   

