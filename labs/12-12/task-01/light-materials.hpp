#pragma once

#include "CProgram.h"

struct MaterialParam {
    glm::vec3 Ambient;
    glm::vec3 Diffuse;
    glm::vec3 Specular;
    float Shininess;
};

inline void sendMaterialParameters(CProgram& program, const MaterialParam& material)
{
    program.SetVec3("myMaterial.Ambient", material.Ambient);
    program.SetVec3("myMaterial.Diffuse", material.Diffuse);
    program.SetVec3("myMaterial.Specular", material.Specular);
    program.SetFloat("myMaterial.Shininess", material.Shininess);
}
