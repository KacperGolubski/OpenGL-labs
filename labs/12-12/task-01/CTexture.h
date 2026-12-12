#pragma once

#include <string>
#include <glad/glad.h>

class CTexture{
    private:
        GLuint idTexture;
        int tex_width;
        int tex_height;
        int tex_n;
        unsigned char *tex_data;

    public:
        explicit CTexture();
        bool LoadTexture(std::string filename);
        void ActiveTexture0();
        void ActiveTexture1();
        void ActiveTexture2();
        void ActiveTexture3();
        void ActiveTexture4();
        void ActiveTexture5();
        void CreateTextureObject(GLenum enum_opengl, GLint wrap_mode); // enum_opengl = GL_RGB or GL_RGBA // wrap_mode = GL_REPEAT or GL_CLAMP_TO_EDGE or GL_MIRRORED_REPEAT or GL_CLAMP_TO_BORDER
        void DeleteBuffers();
};
