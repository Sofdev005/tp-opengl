// ---------------------------------------------------------------
// Model.h - import d'un modele glTF / OBJ avec Assimp.
//
// Differences avec l'ancienne version :
//  - reutilise Mesh et Vertex (position, normale, UV) : un seul
//    format de sommet dans tout le projet, pret pour les textures ;
//  - applique la transformation de chaque noeud du fichier (sinon
//    les parties d'un modele glTF peuvent etre mal placees) ;
//  - la couleur du materiau est envoyee via l'uniform "objectColor".
//
// Utilisation :
//     Model phare;
//     if (phare.charger("models/lighthouse.glb")) { ... }
//     shader.setMat4("model", matrice);
//     phare.dessiner(shader);
// ---------------------------------------------------------------
#pragma once

#include "Mesh.h"
#include "Shader.h"

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <limits>

class Model
{
public:
    struct Bounds { glm::vec3 minimum{0.0f}; glm::vec3 maximum{0.0f}; };

    bool charger(const std::string& chemin)
    {
        Assimp::Importer importer;

        // Pas de aiProcess_FlipUVs : glTF a deja l'origine des UV en haut
        // a gauche, comme stb_image. A revoir si vous importez des .obj.
        const aiScene* scene = importer.ReadFile(
            chemin,
            aiProcess_Triangulate |
            aiProcess_GenSmoothNormals |
            aiProcess_JoinIdenticalVertices |
            aiProcess_ImproveCacheLocality);

        if (!scene || !scene->mRootNode ||
            (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE))
        {
            std::cerr << "ASSIMP ERROR (" << chemin << ") : "
                << importer.GetErrorString() << std::endl;
            return false;
        }

        parties.clear();
        nodeBounds.clear(); houseBounds.clear();
        boundsMin = glm::vec3(std::numeric_limits<float>::max());
        boundsMax = glm::vec3(std::numeric_limits<float>::lowest());
        traiterNoeud(scene->mRootNode, scene, glm::mat4(1.0f), {});

        std::cout << "Modele charge : " << chemin
            << " (" << parties.size() << " maillages)" << std::endl;

        return !parties.empty();
    }

    const glm::vec3& minBounds() const { return boundsMin; }
    const glm::vec3& maxBounds() const { return boundsMax; }
    bool boundsForNode(const std::string& name, Bounds& bounds) const {
        const auto it = nodeBounds.find(name);
        if (it == nodeBounds.end()) return false;
        bounds = it->second; return true;
    }
    std::vector<Bounds> houseBoundsList() const {
        std::vector<Bounds> result; result.reserve(houseBounds.size());
        for (const auto& entry : houseBounds) result.push_back(entry.second);
        return result;
    }

    void dessiner(Shader& shader) const
    {
        for (const Partie& p : parties)
        {
            shader.setVec3("objectColor", p.couleur);
            shader.setBool("objectEmissive", p.emissive);
            p.maillage->dessiner();
        }
        shader.setBool("objectEmissive", false);
    }

private:
    struct Partie
    {
        std::unique_ptr<Mesh> maillage;
        glm::vec3             couleur{ 0.8f };
        bool                  emissive = false;
    };

    std::vector<Partie> parties;
    glm::vec3 boundsMin{0.0f};
    glm::vec3 boundsMax{0.0f};
    std::unordered_map<std::string, Bounds> nodeBounds;
    std::unordered_map<std::string, Bounds> houseBounds;

    // Assimp stocke les matrices par lignes, GLM par colonnes.
    static glm::mat4 versGlm(const aiMatrix4x4& m)
    {
        return glm::transpose(glm::make_mat4(&m.a1));
    }

    static void ajouterPoint(Bounds& bounds, const glm::vec3& point) {
        bounds.minimum = glm::min(bounds.minimum, point);
        bounds.maximum = glm::max(bounds.maximum, point);
    }

    void traiterNoeud(const aiNode* noeud, const aiScene* scene,
        const glm::mat4& parent, std::string houseGroup)
    {
        const glm::mat4 global = parent * versGlm(noeud->mTransformation);
        const std::string nodeName = noeud->mName.C_Str();
        if (nodeName.rfind("House_", 0) == 0 && nodeName.find("_Roof") == std::string::npos)
            houseGroup = nodeName;

        for (unsigned int i = 0; i < noeud->mNumMeshes; ++i)
            traiterMaillage(scene->mMeshes[noeud->mMeshes[i]], scene, global, nodeName, houseGroup);

        for (unsigned int i = 0; i < noeud->mNumChildren; ++i)
            traiterNoeud(noeud->mChildren[i], scene, global, houseGroup);
    }

    void traiterMaillage(const aiMesh* m, const aiScene* scene,
        const glm::mat4& global, const std::string& nodeName, const std::string& houseGroup)
    {
        const glm::mat3 matriceNormale =
            glm::mat3(glm::transpose(glm::inverse(global)));

        std::vector<Vertex> sommets;
        sommets.reserve(m->mNumVertices);

        for (unsigned int i = 0; i < m->mNumVertices; ++i)
        {
            Vertex v;

            const aiVector3D& p = m->mVertices[i];
            v.position = glm::vec3(global * glm::vec4(p.x, p.y, p.z, 1.0f));
            boundsMin = glm::min(boundsMin, v.position);
            boundsMax = glm::max(boundsMax, v.position);
            auto nodeIt = nodeBounds.find(nodeName);
            if (nodeIt == nodeBounds.end()) {
                Bounds b; b.minimum = v.position; b.maximum = v.position;
                nodeBounds.emplace(nodeName, b);
            } else ajouterPoint(nodeIt->second, v.position);
            if (!houseGroup.empty()) {
                auto houseIt = houseBounds.find(houseGroup);
                if (houseIt == houseBounds.end()) {
                    Bounds b; b.minimum = v.position; b.maximum = v.position;
                    houseBounds.emplace(houseGroup, b);
                } else ajouterPoint(houseIt->second, v.position);
            }

            if (m->HasNormals())
            {
                const aiVector3D& n = m->mNormals[i];
                v.normale = glm::normalize(matriceNormale * glm::vec3(n.x, n.y, n.z));
            }

            if (m->HasTextureCoords(0))
                v.texture = glm::vec2(m->mTextureCoords[0][i].x,
                    m->mTextureCoords[0][i].y);

            sommets.push_back(v);
        }

        std::vector<unsigned int> indices;
        indices.reserve(m->mNumFaces * 3);

        for (unsigned int i = 0; i < m->mNumFaces; ++i)
        {
            const aiFace& f = m->mFaces[i];
            if (f.mNumIndices != 3)   // ignore points et lignes
                continue;
            for (unsigned int j = 0; j < 3; ++j)
                indices.push_back(f.mIndices[j]);
        }

        if (indices.empty())
            return;

        Partie partie;
        partie.couleur = couleurMateriau(m, scene);
        partie.emissive = nodeName == "Lantern_Room" || nodeName == "Rotation_Mechanism";
        partie.maillage = std::make_unique<Mesh>(std::move(sommets), std::move(indices));
        parties.push_back(std::move(partie));
    }

    static glm::vec3 couleurMateriau(const aiMesh* m, const aiScene* scene)
    {
        if (m->mMaterialIndex >= scene->mNumMaterials)
            return glm::vec3(0.8f);

        const aiMaterial* materiau = scene->mMaterials[m->mMaterialIndex];

        aiColor4D base;
        if (materiau->Get(AI_MATKEY_BASE_COLOR, base) == AI_SUCCESS)
            return glm::vec3(base.r, base.g, base.b);

        aiColor3D diffuse;
        if (materiau->Get(AI_MATKEY_COLOR_DIFFUSE, diffuse) == AI_SUCCESS)
            return glm::vec3(diffuse.r, diffuse.g, diffuse.b);

        return glm::vec3(0.8f);
    }
};
