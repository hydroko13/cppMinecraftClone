#define GLM_ENABLE_EXPERIMENTAL
#include "shader.h"


Shader::Shader(std::filesystem::path fp, int shaderType) {



    this->shaderType = shaderType;

    std::fstream file;

    file.open(fp, std::ios::in);

    file.seekg(0, std::ios::end);

    int length = file.tellg();

    file.seekg(0, std::ios::beg);

    std::stringstream buf;

    buf << file.rdbuf();

    file.close();

    
    
    this->shaderSource = buf.str();

    this->shaderType = shaderType;

    


    switch (this->shaderType) {
        case SHADER_TYPE_VERT:
            this->glShader = glCreateShader(GL_VERTEX_SHADER);
            break;
        case SHADER_TYPE_FRAG:
            this->glShader = glCreateShader(GL_FRAGMENT_SHADER);
            break;
    }


    


    

    const char* shaderSourceChar = this->shaderSource.c_str();



    glShaderSource(this->glShader, 1, &shaderSourceChar, NULL);
    

 
    


}

void Shader::compile() {
    
    glCompileShader(this->glShader);

    int success;

    char infoLog[512];

    glGetShaderiv(this->glShader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(this->glShader, 512, NULL, infoLog);
        if (shaderType == SHADER_TYPE_FRAG) {
            std::cout << "SHADER COMPILE FAILED:\n\t(SHADER_FRAGMENT)\n\n" << infoLog << std::endl;
        }
        else if (shaderType == SHADER_TYPE_VERT) {
            std::cout << "SHADER COMPILE FAILED:\n\t(SHADER_VERTEX)\n\n" << infoLog << std::endl;
        }
        

        

    }



}   

void Shader::clean() {
    glDeleteShader(this->glShader);
}