// ---------------------------------------------------------------
// Primitives.h - formes de base. Le cube va de -0.5 a +0.5 sur
// chaque axe, avec une normale par face (4 sommets par face) pour
// que chaque face soit eclairee differemment.
// ---------------------------------------------------------------
#pragma once

#include "Mesh.h"

#include <glm/glm.hpp>
#include <vector>

namespace Primitives
{
    struct Donnees
    {
        std::vector<Vertex>       sommets;
        std::vector<unsigned int> indices;
    };

    // Ajoute une face carree : centre c, axes u et v, normale n = u x v.
    // Ordre des sommets antihoraire vu depuis l'exterieur.
    inline void ajouterFace(Donnees& d,
        const glm::vec3& n,
        const glm::vec3& u,
        const glm::vec3& v)
    {
        const glm::vec3 c = n * 0.5f;
        const unsigned int debut = static_cast<unsigned int>(d.sommets.size());

        d.sommets.push_back({ c - u * 0.5f - v * 0.5f, n, { 0.0f, 0.0f } });
        d.sommets.push_back({ c + u * 0.5f - v * 0.5f, n, { 1.0f, 0.0f } });
        d.sommets.push_back({ c + u * 0.5f + v * 0.5f, n, { 1.0f, 1.0f } });
        d.sommets.push_back({ c - u * 0.5f + v * 0.5f, n, { 0.0f, 1.0f } });

        d.indices.insert(d.indices.end(), {
            debut + 0, debut + 1, debut + 2,
            debut + 0, debut + 2, debut + 3 });
    }

    inline Donnees cube()
    {
        const glm::vec3 X(1, 0, 0), Y(0, 1, 0), Z(0, 0, 1);

        Donnees d;
        ajouterFace(d, Z, X, Y);   // avant  (+Z)
        ajouterFace(d, -Z, Y, X);   // arriere (-Z)
        ajouterFace(d, -X, Z, Y);   // gauche (-X)
        ajouterFace(d, X, Y, Z);   // droite (+X)
        ajouterFace(d, Y, Z, X);   // dessus (+Y)
        ajouterFace(d, -Y, X, Z);   // dessous (-Y)
        return d;
    }
}