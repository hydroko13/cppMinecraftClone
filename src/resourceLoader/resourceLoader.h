#pragma once

#include <fstream>
#include <iostream>
#include <filesystem>


// Class that helps get the path of a resource 

class ResourceLoader {

    public:

        std::filesystem::path resources_dir;

        ResourceLoader(const char* resources_dir);

        std::filesystem::path resourcePath(const char* resPath);
};