#include "CTexture.h"
#include <glad/glad.h>
#include <string>
#include <cstdio>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


CTexture::CTexture(){
    idTexture = 0;
    tex_data = nullptr;
    tex_width = 0;
    tex_height = 0;
    tex_n = 0;
}

bool CTexture::LoadTexture(std::string filename){
    tex_data = stbi_load(filename.c_str(), &tex_width, &tex_height, &tex_n, STBI_rgb_alpha);
	if (tex_data == nullptr) {
		printf ("Image cannot be loaded!\n");
        return false;
	}
    return true;
}

void CTexture::ActiveTexture0(){
    glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, idTexture);
}

void CTexture::ActiveTexture1(){
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, idTexture);
}

void CTexture::ActiveTexture2(){
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, idTexture);
}

void CTexture::ActiveTexture3(){
    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, idTexture);
}

void CTexture::ActiveTexture4(){
    glActiveTexture(GL_TEXTURE4);
    glBindTexture(GL_TEXTURE_2D, idTexture);
}

void CTexture::ActiveTexture5(){
    glActiveTexture(GL_TEXTURE5);
    glBindTexture(GL_TEXTURE_2D, idTexture);
}

void CTexture::CreateTextureObject(GLenum enum_opengl, GLint wrap_mode){
    glGenTextures(1, &idTexture);
    glBindTexture(GL_TEXTURE_2D, idTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, enum_opengl, tex_width, tex_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, tex_data);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap_mode);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap_mode);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
}

void CTexture::DeleteBuffers(){
    glDeleteTextures(1, &idTexture);
    stbi_image_free(tex_data);

    idTexture = 0;
    tex_data = nullptr;

    tex_width = 0;
    tex_height = 0;
    tex_n = 0;
}
