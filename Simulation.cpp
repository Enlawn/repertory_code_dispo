#include "Simulation.h"

Simulation::Simulation()
{
    // Initialisation de la graine aléatoire (seed) avec le matériel système
    std::random_device rd;
    _generateur = std::mt19937(rd());
}

Eigen::Vector3d Simulation::generer_point_3D_coeur()
{
    // Distributions uniformes sur chaque axe anatomique du cœur
    std::uniform_real_distribution<double> dist_X(-_demi_largeur_X, _demi_largeur_X);
    std::uniform_real_distribution<double> dist_Y(-_demi_longueur_Y, _demi_longueur_Y);
    std::uniform_real_distribution<double> dist_Z(-_demi_epaisseur_Z, _demi_epaisseur_Z);

    double x = dist_X(_generateur);
    double y = dist_Y(_generateur);
    double z = dist_Z(_generateur);

    return Eigen::Vector3d(x, y, z);
}

Objet_3D Simulation::generer_objet_3D_coeur(int nb_points)
{
    Objet_3D coeur_simule;

    for (int i = 0; i < nb_points; ++i) {
        coeur_simule.add_point(this->generer_point_3D_coeur());
    }

    return coeur_simule;
}

std::vector<Eigen::Vector2d> Simulation::bruiter_points_2D(const std::vector<Eigen::Vector2d>& points2D_parfaits,
    double ecart_type_px)
{
    std::vector<Eigen::Vector2d> points2D_bruites;
    points2D_bruites.reserve(points2D_parfaits.size());

    // Si l'écart-type demandé est nul ou négatif, on renvoie les points sans bruit
    if (ecart_type_px <= 0.0) {
        return points2D_parfaits;
    }

    // Loi normale (Gaussienne) centrée en 0.0 avec un écart-type de 'ecart_type_px'
    std::normal_distribution<double> bruit_gaussien(0.0, ecart_type_px);

    for (size_t i = 0; i < points2D_parfaits.size(); ++i) {
        double u_bruite = points2D_parfaits[i].x() + bruit_gaussien(_generateur);
        double v_bruite = points2D_parfaits[i].y() + bruit_gaussien(_generateur);

        points2D_bruites.push_back(Eigen::Vector2d(u_bruite, v_bruite));
    }

    return points2D_bruites;
}