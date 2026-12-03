// ---------------------------------------------------------------
// main.cpp - fenetre, entrees et boucle de rendu uniquement.
// Le decor est dans Scene.h, les shaders dans shaders/.
// ---------------------------------------------------------------
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

#include <iostream>
#include <sstream>
#include <cmath>
#include <filesystem>
#include <system_error>
#include <array>
#include <fstream>
#include <iomanip>

#ifdef _WIN32
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void*, char*, unsigned long);
#endif

#include "Camera.h"
#include "Shader.h"
#include "Scene.h"
#include "Lighting.h"
#include "Transform.h"
#include "Skybox.h"
#include "SceneOverlay.h"
#include "HouseFireflies.h"
#include "LighthouseBeam.h"
#include "BloomPipeline.h"
#include "Rain.h"
#include "AudioMixer.h"

namespace
{
    const int LARGEUR = 1280;
    const int HAUTEUR = 720;

    Camera* camera = nullptr;

    float derniereSourisX = LARGEUR / 2.0f;
    float derniereSourisY = HAUTEUR / 2.0f;
    bool  premiereSouris = true;
    bool  curseurCapture = true;
    bool  uiVisible = true;
    bool  filaire = false;
    bool  vsync = true;
    bool  dreamEffect = false;
    bool  rainEnabled = false;
    bool  ambienceEnabled = true;
    bool  dreamAudioEnabled = true;
    std::array<float, 3> audioVolumes{0.28f, 0.32f, 0.14f};
    int selectedAudioChannel = 0;
    float audioSavedToast = 0.0f;
    bool  beaconEditMode = false;
    bool  beaconSavePressed = false;
    bool  sparkleEditMode = false;
    bool  sparkleSavePressed = false;
    float beaconSavedToast = 0.0f;

    float deltaTime = 0.0f;

    bool saveAudioSettings() {
        std::ofstream file("audio_settings.txt", std::ios::trunc);
        if (!file) return false;
        file << std::fixed << std::setprecision(2)
             << audioVolumes[0] << ' ' << audioVolumes[1] << ' ' << audioVolumes[2] << '\n';
        return file.good();
    }

    DirectionalLight dirLight;
    PointLight pointLight;
    Spotlight spotlight;
    FogSettings fog;

    void framebufferCallback(GLFWwindow*, int largeur, int hauteur)
    {
        glViewport(0, 0, largeur, hauteur);
    }

    void sourisCallback(GLFWwindow*, double x, double y)
    {
        if (!curseurCapture)
            return;

        if (premiereSouris)
        {
            derniereSourisX = static_cast<float>(x);
            derniereSourisY = static_cast<float>(y);
            premiereSouris = false;
            return;
        }

        const float dx = static_cast<float>(x) - derniereSourisX;
        const float dy = derniereSourisY - static_cast<float>(y);
        derniereSourisX = static_cast<float>(x);
        derniereSourisY = static_cast<float>(y);

        if (camera)
            camera->souris(dx, dy);
    }

    void molette(GLFWwindow*, double, double decalageY)
    {
        if (camera)
            camera->molette(static_cast<float>(decalageY));
    }

    void touche(GLFWwindow* fenetre, int key, int, int action, int)
    {
        if (action != GLFW_PRESS)
            return;

        switch (key)
        {
        case GLFW_KEY_ESCAPE:
            glfwSetWindowShouldClose(fenetre, true);
            break;

        case GLFW_KEY_H:
            break;

        case GLFW_KEY_B:
            beaconEditMode = !beaconEditMode;
            sparkleEditMode = false;
            break;

        case GLFW_KEY_T:
            sparkleEditMode = !sparkleEditMode;
            beaconEditMode = false;
            break;

        case GLFW_KEY_O:
            if (beaconEditMode) beaconSavePressed = true;
            if (sparkleEditMode) sparkleSavePressed = true;
            break;

        case GLFW_KEY_F:
            filaire = !filaire;
            glPolygonMode(GL_FRONT_AND_BACK, filaire ? GL_LINE : GL_FILL);
            break;

        case GLFW_KEY_V:
            vsync = !vsync;
            glfwSwapInterval(vsync ? 1 : 0);
            break;

        case GLFW_KEY_X:
            dreamEffect = !dreamEffect;
            break;

        case GLFW_KEY_R:
            rainEnabled = !rainEnabled;
            break;

        case GLFW_KEY_J:
            ambienceEnabled = !ambienceEnabled;
            break;

        case GLFW_KEY_K:
            dreamAudioEnabled = !dreamAudioEnabled;
            break;

        case GLFW_KEY_1: selectedAudioChannel = 0; break;
        case GLFW_KEY_2: selectedAudioChannel = 1; break;
        case GLFW_KEY_3: selectedAudioChannel = 2; break;
        case GLFW_KEY_Z:
            audioVolumes[static_cast<size_t>(selectedAudioChannel)] =
                glm::max(0.0f, audioVolumes[static_cast<size_t>(selectedAudioChannel)] - 0.05f);
            break;
        case GLFW_KEY_C:
            audioVolumes[static_cast<size_t>(selectedAudioChannel)] =
                glm::min(1.0f, audioVolumes[static_cast<size_t>(selectedAudioChannel)] + 0.05f);
            break;
        case GLFW_KEY_0:
            audioSavedToast = saveAudioSettings() ? 2.0f : -2.0f;
            break;

        case GLFW_KEY_TAB:
            uiVisible = !uiVisible;
            break;

        case GLFW_KEY_CAPS_LOCK:
            curseurCapture = !curseurCapture;
            glfwSetInputMode(fenetre, GLFW_CURSOR,
                curseurCapture ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
            premiereSouris = true;
            break;

        case GLFW_KEY_P:
            spotlight.active = !spotlight.active;
            break;

        case GLFW_KEY_L:
            pointLight.active = !pointLight.active;
            break;

        case GLFW_KEY_M:
            dirLight.active = !dirLight.active;
            break;

        case GLFW_KEY_G:
            fog.enabled = !fog.enabled;
            break;

        case GLFW_KEY_EQUAL:  // + key
        case GLFW_KEY_KP_ADD:
            fog.density = glm::min(fog.density + 0.01f, 0.5f);
            break;

        case GLFW_KEY_MINUS:
        case GLFW_KEY_KP_SUBTRACT:
            fog.density = glm::max(fog.density - 0.01f, 0.0f);
            break;
        }
    }

    void deplacements(GLFWwindow* fenetre, Scene& scene, HouseFireflies& fireflies)
    {
        if (!camera)
            return;

        if (beaconEditMode || sparkleEditMode) {
            const float step = 2.5f * deltaTime;
            glm::vec3 move(0.0f);
            if (glfwGetKey(fenetre, GLFW_KEY_LEFT) == GLFW_PRESS) move.x -= step;
            if (glfwGetKey(fenetre, GLFW_KEY_RIGHT) == GLFW_PRESS) move.x += step;
            if (glfwGetKey(fenetre, GLFW_KEY_UP) == GLFW_PRESS) move.z -= step;
            if (glfwGetKey(fenetre, GLFW_KEY_DOWN) == GLFW_PRESS) move.z += step;
            if (glfwGetKey(fenetre, GLFW_KEY_PAGE_UP) == GLFW_PRESS) move.y += step;
            if (glfwGetKey(fenetre, GLFW_KEY_PAGE_DOWN) == GLFW_PRESS) move.y -= step;
            if (beaconEditMode) {
                scene.moveBeacon(move);
                if (beaconSavePressed) { beaconSavedToast = scene.saveBeaconPosition() ? 2.0f : -2.0f; beaconSavePressed = false; }
            }
            if (sparkleEditMode) {
                fireflies.moveOffset(move);
                if (sparkleSavePressed) { beaconSavedToast = fireflies.saveOffset() ? 2.0f : -2.0f; sparkleSavePressed = false; }
            }
            return;
        }

        if (glfwGetKey(fenetre, GLFW_KEY_W) == GLFW_PRESS)
            camera->clavier(Camera::AVANT, deltaTime);
        if (glfwGetKey(fenetre, GLFW_KEY_S) == GLFW_PRESS)
            camera->clavier(Camera::ARRIERE, deltaTime);
        if (glfwGetKey(fenetre, GLFW_KEY_A) == GLFW_PRESS)
            camera->clavier(Camera::GAUCHE, deltaTime);
        if (glfwGetKey(fenetre, GLFW_KEY_D) == GLFW_PRESS)
            camera->clavier(Camera::DROITE, deltaTime);
        if (glfwGetKey(fenetre, GLFW_KEY_SPACE) == GLFW_PRESS)
            camera->clavier(Camera::HAUT, deltaTime);
        if (glfwGetKey(fenetre, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
            camera->clavier(Camera::BAS, deltaTime);

        camera->vitesse =
            glfwGetKey(fenetre, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ? 15.0f : 5.0f;
    }
}

int main()
{
#ifdef _WIN32
    // Resolve shaders, models, and saved beacon settings beside the executable,
    // regardless of whether Visual Studio or a desktop shortcut launched it.
    char executablePath[32768] = {};
    const unsigned long pathLength = GetModuleFileNameA(nullptr, executablePath,
        static_cast<unsigned long>(sizeof(executablePath)));
    if (pathLength > 0 && pathLength < sizeof(executablePath)) {
        std::error_code pathError;
        std::filesystem::current_path(
            std::filesystem::path(std::string(executablePath, pathLength)).parent_path(), pathError);
    }
#endif
    {
        std::ifstream settings("audio_settings.txt");
        if (settings) {
            float a=audioVolumes[0], r=audioVolumes[1], d=audioVolumes[2];
            if (settings >> a >> r >> d) {
                audioVolumes[0]=glm::clamp(a,0.0f,1.0f);
                audioVolumes[1]=glm::clamp(r,0.0f,1.0f);
                audioVolumes[2]=glm::clamp(d,0.0f,1.0f);
            }
        }
    }
    if (!glfwInit())
    {
        std::cerr << "Echec de glfwInit." << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* fenetre = glfwCreateWindow(
        LARGEUR, HAUTEUR, "The Last Lighthouse - OpenGL", nullptr, nullptr);

    if (!fenetre)
    {
        std::cerr << "Echec de creation de la fenetre." << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(fenetre);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Echec de GLAD." << std::endl;
        glfwDestroyWindow(fenetre);
        glfwTerminate();
        return -1;
    }

    glfwSetFramebufferSizeCallback(fenetre, framebufferCallback);
    glfwSetCursorPosCallback(fenetre, sourisCallback);
    glfwSetScrollCallback(fenetre, molette);
    glfwSetKeyCallback(fenetre, touche);
    glfwSetInputMode(fenetre, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    int fbLargeur = 0, fbHauteur = 0;
    glfwGetFramebufferSize(fenetre, &fbLargeur, &fbHauteur);
    glViewport(0, 0, fbLargeur, fbHauteur);
    glEnable(GL_DEPTH_TEST);

    Camera cam(glm::vec3(0.0f, 4.0f, 18.0f));
    camera = &cam;



    // Les objets OpenGL (Shader, Scene, Meshes) doivent etre detruits
    // AVANT glfwTerminate : on les place dans un bloc.
    {
        Shader shader("shaders/scene.vert", "shaders/scene.frag");
        if (!shader.valide())
        {
            std::cerr << "Shader invalide, arret." << std::endl;
            glfwDestroyWindow(fenetre);
            glfwTerminate();
            return -1;
        }

        Scene scene;
        Skybox skybox;
        SceneOverlay overlay;
        HouseFireflies fireflies(scene.sparkleOrigins());
        Rain rain;
        AudioMixer audio;
        LighthouseBeam visibleBeam;
        BloomPipeline bloom;

        // Configuration des lumieres
        pointLight.position = glm::vec3(3.5f, 1.5f, 1.5f);
        pointLight.range = 7.0f;
        pointLight.intensity = 2.4f;
        spotlight.position = scene.beaconPosition();

        float derniereImage = static_cast<float>(glfwGetTime());
        int images = 0;
        float chrono = 0.0f;
        int fpsAffiche = 0;

        while (!glfwWindowShouldClose(fenetre))
        {
            const float maintenant = static_cast<float>(glfwGetTime());
            deltaTime = maintenant - derniereImage;
            derniereImage = maintenant;
            if (deltaTime > 0.1f)
                deltaTime = 0.1f;

            deplacements(fenetre, scene, fireflies);
            audio.setAmbience(ambienceEnabled);
            audio.setRain(rainEnabled);
            audio.setDream(dreamEffect && dreamAudioEnabled);
            audio.setVolumes(audioVolumes[0], audioVolumes[1], audioVolumes[2]);
            beaconSavedToast = beaconSavedToast > 0.0f ? beaconSavedToast - deltaTime : beaconSavedToast;
            if (audioSavedToast > 0.0f) audioSavedToast -= deltaTime;
            else if (audioSavedToast < 0.0f) audioSavedToast += deltaTime;

            // Slow sweeping horizontal beam, anchored to the imported lantern bounds.
            spotlight.position = scene.beaconPosition();
            const float sweep = maintenant * 0.34f;
            spotlight.direction = glm::normalize(glm::vec3(cos(sweep), -0.035f, sin(sweep)));

            glfwGetFramebufferSize(fenetre, &fbLargeur, &fbHauteur);
            if (fbHauteur == 0)
                fbHauteur = 1;
            const float aspect = static_cast<float>(fbLargeur) / static_cast<float>(fbHauteur);

            glClearColor(fog.color.r, fog.color.g, fog.color.b, 1.0f);
            const bool hdrActive = bloom.begin(fbLargeur, fbHauteur);
            if (!hdrActive) {
                glBindFramebuffer(GL_FRAMEBUFFER, 0);
                glViewport(0, 0, fbLargeur, fbHauteur);
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            }

            // Keep the sky/background effects in fill mode; only the authored
            // 3D scene geometry switches to wireframe.
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

            // Paint the procedural night sky and twinkling stars first.
            skybox.dessiner(cam.matriceProjection(aspect), cam.matriceVue(), maintenant);
            glPolygonMode(GL_FRONT_AND_BACK, filaire ? GL_LINE : GL_FILL);

            shader.use();
            shader.setMat4("view", cam.matriceVue());
            shader.setMat4("projection", cam.matriceProjection(aspect));

            // Envoi des lumieres
            shader.setVec3("dirLightDirection", dirLight.direction);
            shader.setVec3("dirLightColor", dirLight.color);
            shader.setFloat("dirLightIntensity", dirLight.intensity);
            shader.setBool("dirLightActive", dirLight.active);

            const std::vector<glm::vec3> houseLights = scene.houseLightPositions();
            for (int i = 0; i < 6; ++i) {
                const glm::vec3 p = i < static_cast<int>(houseLights.size()) ? houseLights[i] : glm::vec3(0.0f, -10000.0f, 0.0f);
                shader.setVec3("pointLightPos[" + std::to_string(i) + "]", p);
            }
            shader.setVec3("pointLightColor", pointLight.color);
            shader.setFloat("pointLightIntensity", pointLight.intensity);
            shader.setFloat("pointLightRange", pointLight.range);
            shader.setBool("pointLightActive", pointLight.active);

            shader.setVec3("spotlightPos", spotlight.position);
            shader.setVec3("spotlightDir", spotlight.direction);
            shader.setVec3("spotlightColor", spotlight.color);
            shader.setFloat("spotlightIntensity", spotlight.intensity);
            shader.setFloat("spotlightCutoff", spotlight.cutoff);
            shader.setFloat("spotlightOuterCutoff", spotlight.outerCutoff);
            shader.setFloat("spotlightRange", spotlight.range);
            shader.setBool("spotlightActive", spotlight.active);

            // Envoi de la camera et du brouillard
            shader.setVec3("cameraPos", cam.position);
            shader.setBool("fogEnabled", fog.enabled);
            shader.setFloat("fogDensity", fog.density);
            shader.setFloat("fogNear", fog.near);
            shader.setFloat("fogFar", fog.far);
            shader.setVec3("fogColor", fog.color);

            scene.dessiner(shader, maintenant);

            // Particles, beam volume, bloom quad, and HUD remain fully rendered.
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

            fireflies.draw(cam.matriceVue(), cam.matriceProjection(aspect), maintenant);
            if (rainEnabled)
                rain.draw(cam.position, cam.matriceVue(), cam.matriceProjection(aspect), maintenant);
            visibleBeam.draw(spotlight.position, spotlight.direction, cam.matriceVue(), cam.matriceProjection(aspect), spotlight.active);

            if (hdrActive) bloom.finish(fbLargeur, fbHauteur, dreamEffect, maintenant);

            ++images; chrono += deltaTime;
            if (chrono >= 1.0f) { fpsAffiche = images; images = 0; chrono = 0.0f; }
            if (uiVisible) overlay.draw(fbLargeur, fbHauteur, fpsAffiche, spotlight.active, dirLight.active, fog.enabled,
                vsync, filaire, dreamEffect, rainEnabled, ambienceEnabled, dreamAudioEnabled,
                audioVolumes, selectedAudioChannel, audioSavedToast, audio.hasRainTrack());

            glfwSwapBuffers(fenetre);
            glfwPollEvents();
        }
    }

    glfwDestroyWindow(fenetre);
    glfwTerminate();
    return 0;
}

#ifdef _WIN32
// Use the Windows GUI subsystem so the old Visual Studio debug console does
// not appear and prompt for a key after the graphics window has closed.
int __stdcall WinMain(void*, void*, char*, int)
{
    return main();
}
#endif





