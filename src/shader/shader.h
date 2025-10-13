#pragma once
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fstream>
#include <filesystem>
#include <sstream>

#define SHADER_TYPE_VERT 0
#define SHADER_TYPE_FRAG 1

class Shader {
    private:
        std::string shaderSource;
        
        


        
    public:

        int shaderType; // MAYBE MAKE THIS PRIVATE LATER AND ADD GETTERS/SETTERS

        unsigned int glShader;

        Shader(std::filesystem::path fp, int shaderType);

        void compile();

        void clean();

        

        



    
};