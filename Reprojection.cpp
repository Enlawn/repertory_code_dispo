#include "Reprojection.h"

Eigen::Vector2d Reprojection::vue_projeter(const Eigen::Vector3d& point3D, const Vue& vue) const
{

        //Récupération de la matrice P (3x4) de la vue
        Eigen::Matrix<double, 3, 4> P = vue.get_Projec();

        //Passage du point 3D (X, Y, Z) en coordonnées homogènes 4D (X, Y, Z, 1.0)
        Eigen::Vector4d X_homo;
        X_homo << point3D.x(), point3D.y(), point3D.z(), 1.0;

        //Projection matricielle : (3x4) * (4x1) = vecteur (3x1)
        Eigen::Vector3d x_homo = P * X_homo;

        // Division perspective par la 3ème composante w = x_homo(2)
        if (std::abs(x_homo(2)) < 1e-12) {
            std::cerr << "Erreur : Le point 3D se trouve sur le plan focal (w = 0)." << std::endl;
            return Eigen::Vector2d::Zero();
        }

        double u = x_homo(0) / x_homo(2);
        double v = x_homo(1) / x_homo(2);

        return Eigen::Vector2d(u, v);
}

std::vector<Eigen::Vector2d> Reprojection::projeter_5vues(const Eigen::Vector3d& point3D, const std::vector<Vue>& vues) const
{
    std::vector<Eigen::Vector2d> projections_2D;
    projections_2D.reserve(vues.size()); // Optimisation mémoire : réserve directement 5 places

    for (size_t i = 0; i < vues.size(); ++i) {
        // On réutilise notre méthode unitaire pour chaque vue
        Eigen::Vector2d pixel_2D = this->vue_projeter(point3D, vues[i]);
        projections_2D.push_back(pixel_2D);
    }

    return projections_2D;
}

double Reprojection::calc_reprojection_error(const Eigen::Vector3d& point_3D_estime,
    const std::vector<Eigen::Vector2d>& points2D_vues,
    const std::vector<Vue>& vues) const
{
    //nombre d'observations 2D = nombre de vues (pour 1 point / un multiple du nombre de vue pour pls points)
    if ((points2D_vues.size() % vues.size()) !=0 || vues.empty()) {
        std::cerr << "Incohérence entre le nombre de points 2D et le nombre de vues." << std::endl;
        return -1.0;
    }

    //calcule des coordonnées 2D reprojetées sur les 5 vues 
    std::vector<Eigen::Vector2d> points2D_reprojetes = this->projeter_5vues(point_3D_estime, vues);

    //Somme des distances euclidiennes entre chaque point reprojeté et le point observé
    double somme_erreurs = 0.0;
    std::vector<double> erreurs_par_vue;

    size_t N = vues.size();

    //Affiche les erreurs pas vue (vu que je retourne la moyenne, l'affichage se fera dans la méthode)
    std::cout << "->->->->->->->-> Erreur par vue <-<-<-<-<-<-<-<-<-<-" << std::endl;

    for (size_t i = 0; i < N; ++i) {
        // Différence entre le vecteur 2D reprojeté et le vecteur 2D observé
        Eigen::Vector2d ecart = points2D_reprojetes[i] - points2D_vues[i];

        // .norm() dans Eigen calcule directement sqrt(du^2 + dv^2)
        somme_erreurs += ecart.norm();
        erreurs_par_vue.push_back(ecart.norm());
        std::cout << "erreur Vue " << i << " = " << erreurs_par_vue[i] << std::endl;
    }
    // 3. Retourne l'erreur moyenne en pixels par vue
    return somme_erreurs / static_cast<double>(N);
}

// Dans Reprojection.cpp
double Reprojection::calc_reprojection_error(const Eigen::Vector3d& point_3D_estime,
    const std::vector<Observationvue>& observations,
    const std::vector<Vue>& vues) const
{
    if (observations.empty() || vues.empty()) {
        std::cerr << "Erreur : Observations ou vues vides." << std::endl;
        return -1.0;
    }

    double somme_erreurs = 0.0;
    int nb_valides = 0;

    for (const auto& obs : observations) {
        if (obs.vue_index < 0 || obs.vue_index >= static_cast<int>(vues.size())) {
            continue;
        }

        Eigen::Vector2d pixel_reprojete = this->vue_projeter(point_3D_estime, vues[obs.vue_index]);
        double err = (pixel_reprojete - obs.pixel).norm();

        std::cout << "  erreur Vue " << (obs.vue_index + 1) << " = " << err << " px" << std::endl;
        somme_erreurs += err;
        ++nb_valides;
    }

    if (nb_valides == 0) {
        return -1.0;
    }

    return somme_erreurs / static_cast<double>(nb_valides);
}