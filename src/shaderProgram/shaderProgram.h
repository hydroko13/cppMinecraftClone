#pragma once

#include "../shader/shader.h"
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class ShaderProgram {


        


    public:

        unsigned int program;

        ShaderProgram();

        ShaderProgram(Shader vert, Shader frag);


        void link();

        void use();
        
        void clean();



        void setUniform_1i(const char* name, int v);
        void setUniform_2i(const char* name, int v1, int v2);
        void setUniform_3i(const char* name, int v1, int v2, int v3);
        void setUniform_4i(const char* name, int v1, int v2, int v3, int v4);
        void setUniform_1f(const char* name, float v);
        void setUniform_2f(const char* name, float v1, float v2);
        void setUniform_3f(const char* name, float v1, float v2, float v3);
        void setUniform_4f(const char* name, float v1, float v2, float v3, float v4);
        void setUniform_mat4f(const char* name, glm::mat4 mtx);



        



};
