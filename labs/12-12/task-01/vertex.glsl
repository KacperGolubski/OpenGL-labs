// Vertex shader
#version 330 core

// Dane pobrane z VAO
layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec3 inNormal;
layout (location = 2) in vec2 inUV;

// Dane przekazywane do fragment shadera.
smooth out vec2 fragUV;
smooth out vec3 fragPosition;
smooth out vec3 fragNormal;

// Macierze przeslane z main.cpp.
uniform mat4 matProj;
uniform mat4 matView;
uniform mat4 matModel;
uniform vec3 uniColor;




void main()
{
	// Pozycja wierzcholka w przestrzeni sceny
	vec4 worldPosition = matModel * inPosition;

    // Macierz normalna
    mat3 matNormal = mat3(transpose(inverse(matModel)));

    fragPosition = worldPosition.xyz;

	// Normalna w przestrzeni sceny
	fragNormal = normalize(matNormal * inNormal);
    fragUV = inUV;

    // Pozycja po widoku i rzutowaniu
    gl_Position = matProj * matView * worldPosition;
}
