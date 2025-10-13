#define GLM_ENABLE_EXPERIMENTAL
#include "shaderProgram.h"


ShaderProgram::ShaderProgram() {
    
}

    
ShaderProgram::ShaderProgram(Shader vert, Shader frag) {


    program = glCreateProgram();

    glAttachShader(program, vert.glShader);
    glAttachShader(program, frag.glShader);





}


void ShaderProgram::link() {
            
    glLinkProgram(this->program);

    int success;

    glGetProgramiv(program, GL_LINK_STATUS, &success);


    if (!success) {

        char infoLog[512];


        glGetProgramInfoLog(program, 512, NULL, infoLog);

        
        std::cout << "SHADER PROGRAM LINK FAILED:\n\n\n" << infoLog << std::endl;
    }

    
    




}

void ShaderProgram::use() {

    glUseProgram(program);

}

void ShaderProgram::clean() {


    glDeleteProgram(program);

    
}




void ShaderProgram::setUniform_1i(const char* name, int v) {
    unsigned int uniLoc = glGetUniformLocation(program, name);
    glUniform1i(uniLoc, v);
}

void ShaderProgram::setUniform_2i(const char* name, int v1, int v2) {
    unsigned int uniLoc = glGetUniformLocation(program, name);
    glUniform2i(uniLoc, v1, v2);
}

void ShaderProgram::setUniform_3i(const char* name, int v1, int v2, int v3) {
    unsigned int uniLoc = glGetUniformLocation(program, name);
    glUniform3i(uniLoc, v1, v2, v3);
}

void ShaderProgram::setUniform_4i(const char* name, int v1, int v2, int v3, int v4) {
    unsigned int uniLoc = glGetUniformLocation(program, name);
    glUniform4i(uniLoc, v1, v2, v3, v4);
}



void ShaderProgram::setUniform_1f(const char* name, float v) {
    unsigned int uniLoc = glGetUniformLocation(program, name);
    glUniform1f(uniLoc, v);
}

void ShaderProgram::setUniform_2f(const char* name, float v1, float v2) {
    unsigned int uniLoc = glGetUniformLocation(program, name);
    glUniform2f(uniLoc, v1, v2);
}

void ShaderProgram::setUniform_3f(const char* name, float v1, float v2, float v3) {
    unsigned int uniLoc = glGetUniformLocation(program, name);
    glUniform3f(uniLoc, v1, v2, v3);
}

void ShaderProgram::setUniform_4f(const char* name, float v1, float v2, float v3, float v4) {
    unsigned int uniLoc = glGetUniformLocation(program, name);
    glUniform4f(uniLoc, v1, v2, v3, v4);
}

void ShaderProgram::setUniform_mat4f(const char* name, glm::mat4 mtx) {
    unsigned int uniLoc = glGetUniformLocation(program, name);
    glUniformMatrix4fv(uniLoc, 1, GL_FALSE, glm::value_ptr(mtx));
    // GL_FALSE is transpose value, we don't need this for now
}
