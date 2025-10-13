#define GLM_ENABLE_EXPERIMENTAL
#include "texture.h"

Texture::Texture() {

}

Texture::Texture(const char* filename) {


    glGenTextures(1, &gputexture);
    glBindTexture(GL_TEXTURE_2D, gputexture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);


    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    int iwidth, iheight, nrChannels;
    
    stbi_set_flip_vertically_on_load(true);

    unsigned char* data = stbi_load(filename, &iwidth, &iheight, &nrChannels, 0);


    if (data) {
        if (nrChannels == 4) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, iwidth, iheight, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        }
        else if (nrChannels == 3) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, iwidth, iheight, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        }
        else if (nrChannels == 1) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, iwidth, iheight, 0, GL_RED, GL_UNSIGNED_BYTE, data);
        }



        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else {
        std::cout << "Failed to load texture: " << filename << std::endl;
    }


    stbi_image_free(data);

}

void Texture::bind() {
    glBindTexture(GL_TEXTURE_2D, gputexture);
}