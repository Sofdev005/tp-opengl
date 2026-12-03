#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <cmath>
#include <string>
#include <iostream>


int main()
{
    // ============================================================
    // LEVEL 3.1 - INITIALISATION DE GLFW
    // ============================================================

    if (!glfwInit())
    {
        std::cerr << "Erreur : impossible d'initialiser GLFW." << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    // ============================================================
    // CREATION DE LA FENETRE
    // ============================================================

    const int largeur = 1280;
    const int hauteur = 720;

    GLFWwindow* window = glfwCreateWindow(
        largeur,
        hauteur,
        "TP1 | Tajri soufiane et Abouelaaz soufiane",
        nullptr,
        nullptr
    );

    if (window == nullptr)
    {
        std::cerr << "Erreur : impossible de creer la fenetre." << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);


    // ============================================================
    // INITIALISATION DE GLAD
    // ============================================================

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Erreur : impossible d'initialiser GLAD." << std::endl;
        glfwTerminate();
        return -1;
    }


    // ============================================================
    // VSYNC
    // ============================================================

    glfwSwapInterval(1);


    // ============================================================
    // VARIABLES POUR L'ANIMATION
    // ============================================================

    double dernierTemps = glfwGetTime();

    double tempsAnimation = 0.0;

    bool pause = false;

    float vitesse = 1.0f;

    int palette = 1;


    // ============================================================
    // VARIABLES POUR LE FPS
    // ============================================================

    double derniereMesure = glfwGetTime();

    int imagesComptees = 0;


    // ============================================================
    // ETAT DES TOUCHES
    // ============================================================

    bool espacePrecedent = false;
    bool touche1Precedente = false;
    bool touche2Precedente = false;
    bool touche3Precedente = false;


    // ============================================================
    // BOUCLE PRINCIPALE
    // ============================================================

    while (!glfwWindowShouldClose(window))
    {
        // --------------------------------------------------------
        // TEMPS
        // --------------------------------------------------------

        double maintenant = glfwGetTime();

        double deltaTime = maintenant - dernierTemps;

        dernierTemps = maintenant;


        // --------------------------------------------------------
        // INPUT
        // --------------------------------------------------------

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }


        // --------------------------------------------------------
        // PAUSE AVEC ESPACE
        // --------------------------------------------------------

        bool espaceActuel =
            glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;

        if (espaceActuel && !espacePrecedent)
        {
            pause = !pause;
        }

        espacePrecedent = espaceActuel;


        // --------------------------------------------------------
        // CHANGEMENT DE PALETTE
        // --------------------------------------------------------

        bool touche1Actuelle =
            glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS;

        bool touche2Actuelle =
            glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS;

        bool touche3Actuelle =
            glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS;


        if (touche1Actuelle && !touche1Precedente)
        {
            palette = 1;
        }

        if (touche2Actuelle && !touche2Precedente)
        {
            palette = 2;
        }

        if (touche3Actuelle && !touche3Precedente)
        {
            palette = 3;
        }


        touche1Precedente = touche1Actuelle;
        touche2Precedente = touche2Actuelle;
        touche3Precedente = touche3Actuelle;


        // --------------------------------------------------------
        // VITESSE AVEC LES FLECHES
        // --------------------------------------------------------

        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        {
            vitesse += 0.5f * static_cast<float>(deltaTime);
        }

        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        {
            vitesse -= 0.5f * static_cast<float>(deltaTime);

            if (vitesse < 0.1f)
            {
                vitesse = 0.1f;
            }
        }


        // --------------------------------------------------------
        // TEMPS D'ANIMATION
        // --------------------------------------------------------

        if (!pause)
        {
            tempsAnimation +=
                deltaTime * static_cast<double>(vitesse);
        }


        // ========================================================
        // SOURIS
        // ========================================================

        double sourisX;
        double sourisY;

        glfwGetCursorPos(window, &sourisX, &sourisY);


        float positionSouris =
            static_cast<float>(sourisX / largeur);

        if (positionSouris < 0.0f)
        {
            positionSouris = 0.0f;
        }

        if (positionSouris > 1.0f)
        {
            positionSouris = 1.0f;
        }


        // ========================================================
        // COULEURS
        // ========================================================

        float r;
        float g;
        float b;


        if (palette == 1)
        {
            r = 0.5f +
                0.5f *
                std::sin(
                    static_cast<float>(tempsAnimation)
                    + positionSouris * 3.0f
                );

            g = 0.5f +
                0.5f *
                std::sin(
                    static_cast<float>(tempsAnimation)
                    + 2.0f
                    + positionSouris * 2.0f
                );

            b = 0.5f +
                0.5f *
                std::sin(
                    static_cast<float>(tempsAnimation)
                    + 4.0f
                    + positionSouris * 4.0f
                );
        }
        else if (palette == 2)
        {
            r = 0.5f +
                0.5f *
                std::sin(
                    static_cast<float>(tempsAnimation)
                    + positionSouris * 4.0f
                );

            g = 0.15f +
                0.15f *
                std::sin(
                    static_cast<float>(tempsAnimation)
                    + 2.0f
                );

            b = 0.05f +
                0.05f *
                std::sin(
                    static_cast<float>(tempsAnimation)
                    + 4.0f
                );
        }
        else
        {
            r = 0.05f +
                0.05f *
                std::sin(
                    static_cast<float>(tempsAnimation)
                    + 4.0f
                );

            g = 0.5f +
                0.5f *
                std::sin(
                    static_cast<float>(tempsAnimation)
                    + positionSouris * 3.0f
                );

            b = 0.5f +
                0.5f *
                std::sin(
                    static_cast<float>(tempsAnimation)
                    + 2.0f
                );
        }


        // ========================================================
        // RENDU
        // ========================================================

        glClearColor(r, g, b, 1.0f);

        glClear(GL_COLOR_BUFFER_BIT);


        // ========================================================
        // FPS
        // ========================================================

        imagesComptees++;

        if (maintenant - derniereMesure >= 0.5)
        {
            double ips =
                imagesComptees /
                (maintenant - derniereMesure);

            std::string titre =
                "TP1 | tajri soufiane et abouelaaz soufiane | " +
                std::to_string(static_cast<int>(ips)) +
                " images/s";

            glfwSetWindowTitle(
                window,
                titre.c_str()
            );

            imagesComptees = 0;

            derniereMesure = maintenant;
        }


        // ========================================================
        // AFFICHAGE
        // ========================================================

        glfwSwapBuffers(window);

        glfwPollEvents();
    }


    // ============================================================
    // FIN
    // ============================================================

    glfwTerminate();

    return 0;
}