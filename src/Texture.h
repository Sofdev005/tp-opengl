// ---------------------------------------------------------------
// Texture.h - Chargement et gestion des textures avec mipmaps
// Supporte les textures diffuse et specular
// ---------------------------------------------------------------
#pragma once

#include <glad/glad.h>
#include <string>
#include <iostream>

class Texture
{
public:
    unsigned int ID = 0;
    std::string path;
    std::string type;  // "diffuse", "specular", "normal"

    Texture() = default;

    Texture(const std::string& cheminTexture, const std::string& typeTexture = "diffuse")
        : path(cheminTexture), type(typeTexture)
    {
        charger(cheminTexture);
    }

    ~Texture()
    {
        if (ID)
            glDeleteTextures(1, &ID);
    }

    // Pas de copie
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    // Deplacement
    Texture(Texture&& other) noexcept
        : ID(other.ID), path(std::move(other.path)), type(std::move(other.type))
    {
        other.ID = 0;
    }

    Texture& operator=(Texture&& other) noexcept
    {
        if (this != &other)
        {
            if (ID)
                glDeleteTextures(1, &ID);
            ID = other.ID;
            path = std::move(other.path);
            type = std::move(other.type);
            other.ID = 0;
        }
        return *this;
    }

    bool charger(const std::string& cheminTexture)
    {
        // Utilisera stb_image.h pour charger
        // Pour maintenant, on cree une texture blanche par defaut
        if (ID)
            glDeleteTextures(1, &ID);

        glGenTextures(1, &ID);
        glBindTexture(GL_TEXTURE_2D, ID);

        // Parametres de texture
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // Texture blanche par defaut 1x1
        unsigned char white[] = { 255, 255, 255, 255 };
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white);
        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);
        return true;
    }

    void bind(unsigned int textureUnit = 0) const
    {
        glActiveTexture(GL_TEXTURE0 + textureUnit);
        glBindTexture(GL_TEXTURE_2D, ID);
    }

    void unbind() const
    {
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    bool isValid() const { return ID != 0; }
};

