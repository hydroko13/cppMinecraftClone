#pragma once

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stb_image.h>

// FIX LINKING ERRORS WHEN YOU COME BACK FROM SPORT

class Texture {
public:

	unsigned int gputexture;

	Texture();

	Texture(const char* filename);


    void bind();





};