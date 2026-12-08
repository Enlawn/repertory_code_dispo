#pragma once

#include "Modelisation_mat.h"

#include <Eigen/Dense>
#include <vector>
#include <random>
#include "Objet_3D.h"

class Simulation
{
public:
    // constructeur n destructeur
    Simulation();
    ~Simulation() = default;

    //Génère un seul point 3D aléatoire (X, Y, Z) dans le volume du cœur (en mm)
    Eigen::Vector3d generer_point_3D_coeur();

    //Génère un Objet_3D complet contenant 'nb_points' points 3D dans le volume du cœur
    Objet_3D generer_objet_3D_coeur(int nb_points);

    //Ajoute un bruit gaussien (en pixels) sur les points 2D projetés
    // ecart_type_px représente l'erreur moyenne d'annotation (ex: 0.5, 1.0 ou 2.0 pixels)
    std::vector<Eigen::Vector2d> bruiter_points_2D(const std::vector<Eigen::Vector2d>& points2D_parfaits,
        double ecart_type_px);

private:
    // Moteur pseudo-aléatoire Mersenne Twister (conservé en attribut pour ne l'initialiser qu'une fois)
    std::mt19937 _generateur;

    // Demi-dimensions moyennes d'un cœur humain (en millimètres) autour de l'isocentre (0,0,0)
    const double _demi_largeur_X = 42.5; // Largeur transversale : 8.5 cm (85 mm) -> [-42.5, +42.5]
    const double _demi_longueur_Y = 60.0; // Longueur : 12 cm (120 mm)            -> [-60.0, +60.0]
    const double _demi_epaisseur_Z = 30.0; // Épaisseur antéropostérieure : 6 cm   -> [-30.0, +30.0]
};
