// -------------------------------------------------
// Programowanie grafiki 3D w OpenGL / UG
// -------------------------------------------------
// Przyklad programu, w ktorym wczytujemy dane
// modelu 3D z pliku w formacie OBJ.
// -------------------------------------------------
// Szablon aplikacji w OpenGL korzystajacej
// z GLFW zamiast freeGLUT
//
// Kompilacja pod windowsem
// g++ plik.cpp glad.c -lglfw3 -lopengl32 -lgdi32
//
// Wymagana jest bibliteka glad
// https://glad.dav1d.de/
//
// Loader GLAD i aplikacja korzystaja z OpenGL 3.3 Core.
// -------------------------------------------------
#include <stdio.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <random>
#include <string>
#include <vector>

// Bibliteka GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Okno aplikacji
int windowWidth = 600, windowHeight = 600;
const char *windowTitle = "OpenGL w GLFW (obrot klawiszami WSAD oraz mysza)";

// Funkcje pomocnicze
#include "utilities.hpp"

// Klasa CProgram do obslugi potoku OpenGL
#include "CProgram.h"

// Klasa CMesh do obslugi obiektow 3D wczytanych z plikow OBJ
#include "CMesh.h"

// Klasa CTexture 
#include "CTexture.h"
#include "light-materials.hpp"

// Identyfikator obiektow programu
CProgram program;

// Identyfikatory obiektow VAO i VBO dla obiektu 3D wczytanego z pliku OBJ
CMesh Terrain_OBJ;
CMesh Grass_OBJ;
CMesh Stone_OBJ;
CMesh Sphere_OBJ;

// Identyfikator tekstury
CTexture Terrain_TXT;
CTexture Grass_TXT;
CTexture Stone_TXT;
constexpr int sphereCount = 4;
CTexture Sphere_TXT[sphereCount];

bool lightingEnabled = true;

enum {
    OBJ_TERRAIN,
    OBJ_GRASS,
    OBJ_STONE,
    OBJ_SPHERE
};

const MaterialParam myMaterials[OBJ_SPHERE + sphereCount] = {
    {glm::vec3(0.2f), glm::vec3(0.8f), glm::vec3(1.0f), 32.0f}, // teren
    {glm::vec3(0.2f), glm::vec3(0.7f), glm::vec3(1.0f), 32.0f}, // trawa
    {glm::vec3(0.2f), glm::vec3(0.8f), glm::vec3(0.5f), 32.0f}, // kamien
    {glm::vec3(0.2f), glm::vec3(1.0f), glm::vec3(0.0f), 32.0f}, // sfera 1 - matowa
    {glm::vec3(0.2f), glm::vec3(0.8f), glm::vec3(1.0f), 64.0f}, // sfera 2 - blyszczaca
    {glm::vec3(0.2f), glm::vec3(0.6f), glm::vec3(1.0f), 32.0f}, // sfera 3
    {glm::vec3(0.2f), glm::vec3(0.4f), glm::vec3(0.0f), 32.0f}, // sfera 4 - matowa
};

constexpr float grassHeight = 0.7f;
std::vector<glm::vec3> grassPositions(5000);

// Macierze transformacji i rzutowania
glm::mat4 matProj;
glm::mat4 matView;
glm::mat4 matModelBase;	// wspolna dla wszystkich obiektow


// Obrot sceny i pozycja kamery.
const float pi = 3.14;
float angleY = 0.0f;
float angleX = 0.0f;
const glm::vec3 scenePosition(0.0f, 0.0f, -10.0f);
const glm::vec3 sphereOrbitCenter(0.0f, 6.0f, 0.0f);
const glm::vec3 sphereOrbitOffsets[sphereCount] = {
    { 3.0f, 0.0f,  0.0f},
    { 0.0f, 0.0f,  3.0f},
    {-3.0f, 0.0f,  0.0f},
    { 0.0f, 0.0f, -3.0f},
};
const glm::vec3 initialCameraPosition(0.0f, 0.0f, 2.5f);
const glm::vec3 initialCameraOffset = initialCameraPosition - (scenePosition + sphereOrbitCenter);
const glm::vec3 cameraDirection = glm::normalize(initialCameraOffset);
float cameraDistance = glm::length(initialCameraOffset);
constexpr float minCameraDistance = 5.0f;
int specularModel = 1;




// ---------------------------------------
void DisplayScene()
{
	// Zmienna czasu
	float time_anim = static_cast<float>(glfwGetTime());

	// Czyszczenie bufora koloru
	glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );


	// Wspolne przesuniecie i obrot sceny
	const glm::vec3 top_of_the_scene(0.0f, 1.0f, 0.0f);
	matModelBase = glm::mat4(1.0f);
	matModelBase = glm::translate(matModelBase, scenePosition);
	matModelBase = glm::rotate(matModelBase, angleX, glm::vec3(1.0f, 0.0f, 0.0f));
	matModelBase = glm::rotate(matModelBase, angleY, top_of_the_scene);

	// Kamera patrzy na srodek orbity.
	glm::vec3 orbitCenter = glm::vec3(matModelBase * glm::vec4(sphereOrbitCenter, 1.0f));
	glm::vec3 cameraPosition = orbitCenter + cameraDirection * cameraDistance;
	matView = glm::lookAt(cameraPosition, orbitCenter, top_of_the_scene);




	// Wlaczenie potoku
	program.UseProgram();

		// Przekazujemy macierze modelu, widoku i rzutowania do potoku
		program.SetMat4("matProj", matProj);
		program.SetMat4("matView", matView);

		// Ustawienie i przekazanie lampy
		
		program.SetVec3("myLight.Specular", glm::vec3(1.2f)); // Sila odblasku
		program.SetInt("specularModel", specularModel);
		if (lightingEnabled) {
    		program.SetInt("lightingEnabled", 1);
		} else {
    		program.SetInt("lightingEnabled", 0);
		}
		program.SetVec3("myLight.Position", glm::vec3(2.0f, 3.0f, -7.0f)); // Pozycja lampy w przestrzeni
		program.SetVec3("myLight.Ambient", glm::vec3(0.1f, 0.1f, 0.1f)); // Swiatlo otoczenia
		program.SetVec3("myLight.Diffuse", glm::vec3(1.8f)); // Sila swiatla rozproszonego
		program.SetVec3("myLight.Attenuation", glm::vec3(1.0f, 0.0f, 0.03f)); // Tlumienie zalezne od odleglosci
		program.SetVec3("cameraPos", glm::vec3(glm::inverse(matView)[3]));

		// Uruchamianie potoku (rendering)
		Terrain_OBJ.SetMatrix(matModelBase);
		program.SetMat4("matModel", Terrain_OBJ.GetPositionMatrix());
		Terrain_TXT.ActiveTexture0();
		program.SetInt("tex", 0);
		sendMaterialParameters(program, myMaterials[OBJ_TERRAIN]);
		Terrain_OBJ.DrawMesh();

		// Kamien na ziemi pod srodkiem orbity.
		const glm::vec3 stonePosition(sphereOrbitCenter.x, grassHeight, sphereOrbitCenter.z);
		Stone_OBJ.SetMatrix(glm::translate(matModelBase, stonePosition));
		program.SetMat4("matModel", Stone_OBJ.GetPositionMatrix());
		Stone_TXT.ActiveTexture0();
		sendMaterialParameters(program, myMaterials[OBJ_STONE]);
		Stone_OBJ.DrawMesh();

		Grass_TXT.ActiveTexture0();
		program.SetInt("tex", 0);
		sendMaterialParameters(program, myMaterials[OBJ_GRASS]);
		for (const glm::vec3& position : grassPositions) {
			Grass_OBJ.SetMatrix(glm::translate(matModelBase, position));
			program.SetMat4("matModel", Grass_OBJ.GetPositionMatrix());
			Grass_OBJ.DrawMesh();
		}

		// Wspolny obrot wokol srodka orbity
		float orbitAngle = -0.5f * time_anim;
		glm::mat4 orbitModel = glm::translate(matModelBase, sphereOrbitCenter);
		orbitModel = glm::rotate(orbitModel, orbitAngle, top_of_the_scene);

		for (int i = 0; i < sphereCount; ++i) {
			glm::mat4 sphereModel = glm::translate(orbitModel, sphereOrbitOffsets[i]);
			sphereModel = glm::rotate(sphereModel, 1.4f * time_anim - orbitAngle, top_of_the_scene);
			Sphere_OBJ.SetMatrix(glm::scale(sphereModel, glm::vec3(2.0f)));

			Sphere_TXT[i].ActiveTexture0();
			program.SetMat4("matModel", Sphere_OBJ.GetPositionMatrix());
			sendMaterialParameters(program, myMaterials[OBJ_SPHERE + i]);
			Sphere_OBJ.DrawMesh();
		}
		glBindVertexArray( 0 );


	// Wylaczanie potoku
	program.UnuseProgram();
}

// ---------------------------------------
void Initialize(const std::filesystem::path& executableDirectory)
{
	const auto assetDirectory = executableDirectory / "assets";

	// Ustawianie koloru, ktorym bedzie czyszczony bufor koloru
	glClearColor( 0.5f, 0.5f, 0.5f, 1.0f );
	glEnable(GL_DEPTH_TEST);


	// Obliczanie macierzy rzutowania perspektywicznego
	// za pierwszym razem (po utworzeniu okna aplikacji)
	if (windowHeight != 0)
		matProj = glm::perspective(glm::radians(80.0f), windowWidth/(float)windowHeight, 0.1f, 100.0f);

	// Wczytywanie danych z plikow OBJ

	if (!Terrain_OBJ.LoadMesh((assetDirectory / "terrain.obj").string())) {
		std::cerr << "Failed to load terrain.obj" << std::endl;
		exit(EXIT_FAILURE);
	}

	if (!Grass_OBJ.LoadMesh((assetDirectory / "grass.obj").string())) {
		std::cerr << "Failed to load grass.obj" << std::endl;
		exit(EXIT_FAILURE);
	}

	if (!Stone_OBJ.LoadMesh((assetDirectory / "rock.obj").string())) {
		std::cerr << "Failed to load rock.obj" << std::endl;
		exit(EXIT_FAILURE);
	}

	if (!Sphere_OBJ.LoadMesh((assetDirectory / "sphere.obj").string())) {
		std::cerr << "Failed to load sphere.obj" << std::endl;
		exit(EXIT_FAILURE);
	}

	// Wczytywanie tekstury z pliku .png

	if(!Terrain_TXT.LoadTexture((assetDirectory / "terrain.png"))){
		std::cerr << "Failed to load terrain.png" << std::endl;
		exit(EXIT_FAILURE);
	}

	if(!Grass_TXT.LoadTexture((assetDirectory / "grass.png"))){
		std::cerr << "Failed to load grass.png" << std::endl;
		exit(EXIT_FAILURE);
	}

	if (!Stone_TXT.LoadTexture((assetDirectory / "stone.png").string())) {
		std::cerr << "Failed to load stone.png" << std::endl;
		exit(EXIT_FAILURE);
	}

	for (int i = 0; i < sphereCount; ++i) {
		const std::string textureName = "sphere_" + std::to_string(i + 1) + ".png";
		if (!Sphere_TXT[i].LoadTexture((assetDirectory / textureName).string())) {
			std::cerr << "Failed to load " << textureName << std::endl;
			exit(EXIT_FAILURE);
		}
	}

	// Buffory dla terenu
	Terrain_OBJ.CoordBuffer();
	Terrain_OBJ.ColorBuffer(Terrain_OBJ.GetVertices());
	Terrain_OBJ.UVBuffer();

	// Buffory dla trawy
	Grass_OBJ.CoordBuffer();
	Grass_OBJ.ColorBuffer(Grass_OBJ.GetVertices());
	Grass_OBJ.UVBuffer();

	// Buffory dla kamienia
	Stone_OBJ.CoordBuffer();
	Stone_OBJ.ColorBuffer(Stone_OBJ.GetVertices());
	Stone_OBJ.UVBuffer();

	// Buffory dla sfer
	Sphere_OBJ.CoordBuffer();
	Sphere_OBJ.ColorBuffer(Sphere_OBJ.GetVertices());
	Sphere_OBJ.UVBuffer();

	// Obiekt tekstury
	Terrain_TXT.CreateTextureObject(GL_RGBA, GL_REPEAT);
	Grass_TXT.CreateTextureObject(GL_RGBA, GL_REPEAT);
	Stone_TXT.CreateTextureObject(GL_RGBA, GL_REPEAT);
	for (CTexture& texture : Sphere_TXT) {
		texture.CreateTextureObject(GL_RGBA, GL_REPEAT);
	}

	std::mt19937 rng(42); // Stale ziarno losowania.
	std::uniform_real_distribution<float> coordinate(-50.0f, 50.0f);
	for (glm::vec3& position : grassPositions) {
		float x = coordinate(rng);
		float z = coordinate(rng);
		position = glm::vec3(x, grassHeight, z);
	}

	// Potok
	program.CreateProgram();
	program.AttachShaderVertexShader((executableDirectory / "vertex.glsl").string());
	program.AttachShaderFragmentShader((executableDirectory / "fragment.glsl").string());
	program.LinkProgram();

	


	glBindVertexArray( 0 );
}

// ---------------------------------------------------
// funkcja zwrotna do obslugi zmiany rozmiaru framebuffera
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    windowWidth = width;
    windowHeight = height;


    // Viewport
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);

	//	Obliczanie macierzy rzutowania perspektywicznego
	matProj = glm::perspective(glm::radians(70.0f), width/(float)height, 0.1f, 100.0f );

}


// ---------------------------------------------------
// funkcja zwrotna do obslugi klawiatury
static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (action == GLFW_PRESS)
	{
		switch(key)
		{
		case GLFW_KEY_ESCAPE:
			glfwSetWindowShouldClose(window, GLFW_TRUE);
			break;

		case GLFW_KEY_1:
    		specularModel = 1;
    		break;

		case GLFW_KEY_2:
    		specularModel = 2;
    		break;

		case GLFW_KEY_W:
			angleX += 0.1f;
			break;

		case GLFW_KEY_S:
			angleX -= 0.1f;
			break;

		case GLFW_KEY_D:
			angleY += 0.1f;
			break;

		case GLFW_KEY_A:
			angleY -= 0.1f;
			break;
		case GLFW_KEY_EQUAL:
			cameraDistance = std::max(minCameraDistance, cameraDistance - 0.1f);
			break;
		case GLFW_KEY_MINUS:
			cameraDistance += 0.1f;
			break;
		case GLFW_KEY_L:
    		lightingEnabled = !lightingEnabled;
   			break;
		default:
			printf("Nacisnieto klawisz %d \n", key);
			break;
		}
	}
}

// ---------------------------------------------------
// funkcja zwrotna do obslugi scrolla myszy
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	cameraDistance = std::max(minCameraDistance, cameraDistance - static_cast<float>(yoffset));
}

// --------------------------------------------------------------
// funkcja zwrotna do obslugi ruchu kursora myszy
static void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
	if (__mouse_press && __mouse_button == GLFW_MOUSE_BUTTON_LEFT)
	{
		angleX += (ypos - __mouse_buttonY)/(float)windowWidth;
		angleY += (xpos - __mouse_buttonX)/(float)windowHeight;
        __mouse_buttonX = xpos;
        __mouse_buttonY = ypos;
	}
}


// ---------------------------------------------------
int main( int argc, char *argv[] )
{
	// Kontekst i okno aplikacji
    GLFWwindow* window = nullptr;
	Initialize_GLFW(window);


	// Inicjalizacja sceny
	Initialize(std::filesystem::canonical(argv[0]).parent_path());


	// Glowna petla
	while (!glfwWindowShouldClose(window))
	{
		// Obsluga zdarzen
		glfwPollEvents();

		// Render Sceny
		DisplayScene();

		glfwSwapBuffers(window);
	}


	// Czyszczenie
	program.DeleteProgram();
	Terrain_OBJ.DeleteBuffers();
	Terrain_TXT.DeleteBuffers();
	Grass_OBJ.DeleteBuffers();
	Grass_TXT.DeleteBuffers();
	Stone_OBJ.DeleteBuffers();
	Stone_TXT.DeleteBuffers();
	Sphere_OBJ.DeleteBuffers();
	for (CTexture& texture : Sphere_TXT) {
		texture.DeleteBuffers();
	}
	glfwDestroyWindow(window);
	glfwTerminate();
	exit(EXIT_SUCCESS);
}
