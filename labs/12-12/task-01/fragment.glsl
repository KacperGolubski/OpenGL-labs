// Fragment shader
#version 330 core

// Dane z vertex shadera po interpolacji.
smooth in vec2 fragUV;
smooth in vec3 fragPosition;
smooth in vec3 fragNormal;

uniform sampler2D tex;
out vec4 outColor;

struct LightParam {
    vec3 Ambient;
    vec3 Diffuse;
    vec3 Specular;
    vec3 Attenuation;
    vec3 Position;
};

struct MaterialParam {
    vec3 Ambient;
    vec3 Diffuse;
    vec3 Specular;
    float Shininess;
};

// Parametry lampy i materialu z main.cpp
uniform LightParam myLight;
uniform MaterialParam myMaterial;
uniform vec3 cameraPos;
uniform int specularModel;
uniform bool lightingEnabled;

// Oswietlenie punktowe.
vec3 calculatePointLight(vec3 Position, vec3 Normal, LightParam light, MaterialParam material)
{
	// Stale swiatlo otoczenia
	vec3 ambientPart = light.Ambient * material.Ambient;

	// Kierunek od fragmentu do lampy
	vec3 L = normalize(light.Position - Position);

	// Jasnosc zalezna od kata padania swiatla.
	float diff = max(dot(L, Normal), 0.0);
	vec3 diffusePart = diff * light.Diffuse * material.Diffuse;

	// Kierunek od fragmentu do kamery
	vec3 E = normalize(cameraPos - Position);

	float spec;
	if (specularModel == 1) {
		// Phong. Odbicie kierunku -E wzgledem normalnej.
		vec3 R = reflect(-E, Normal);
		spec = pow(max(dot(R, L), 0.0), material.Shininess);
	} else {
		// Blinn-Phong. Kierunek w polowie miedzy lampa a kamera.
		vec3 H = normalize(L + E);
		spec = pow(max(dot(H, Normal), 0.0), material.Shininess);
	}

	vec3 specularPart = spec * light.Specular * material.Specular;

	// Odleglosc od lampy i tlumienie swiatla
	float LV = distance(Position, light.Position);
	float latt = 1.0 / (light.Attenuation.x + light.Attenuation.y * LV + light.Attenuation.z * LV * LV);

	// Laczny wspolczynnik oswietlenia
	vec3 lightCoef = ambientPart + latt * (diffusePart + specularPart);
	return lightCoef;
}

void main()
{
	vec4 color = texture(tex, fragUV);

	if (!lightingEnabled) {
		outColor = color;
		return;
	}

	// Przywrocenie jednostkowej dlugosci normalnej
	vec3 Normal = normalize(fragNormal);
	vec3 lightCoef = calculatePointLight(fragPosition, Normal, myLight, myMaterial);

	// Kolor z tekstury pomnozony przez jasnosc
	outColor = vec4(lightCoef * color.rgb, color.a);
}
