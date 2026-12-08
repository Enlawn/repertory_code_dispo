#pragma once
#include "Vue.h"
#include <vector>
#include <Eigen/Dense>
#include <Eigen/SVD>
#include <filesystem>
#include "Donnee_reelle.h"

class Reconstruction_3D
{
public:
    // Constructeur prenant les 5 chemins JSON
    Reconstruction_3D(std::filesystem::path p1, std::filesystem::path p2,
        std::filesystem::path p3, std::filesystem::path p4,
        std::filesystem::path p5);

    // Algorithme DLT + SVD : prend les 5 coordonnées (u,v) d'un point d'intérêt et renvoie sa position 3D
    Eigen::Vector3d triangulation_DLT(const std::vector<Eigen::Vector2d>& observations_2D);
    const std::vector<Vue>& get_5vues() const;
    //changement effectué : passage par référence pour éviter copie inutile quand on utilise des points réeels

    // Surcharge de la triangulation 3D pour nos données réelles
    Eigen::Vector3d triangulation_DLT(const std::vector<Observationvue>& donneereel);

private:
    std::vector<Vue> _5vues;

    // Stockage des points reconstruits
    std::vector<Eigen::Vector3d> _points3D_reconstruits;
};