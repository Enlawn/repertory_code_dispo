#include "Reconstruction_3D.h"


// Initialisation directe du vecteur avec les objets Vue créés à la volée
Reconstruction_3D::Reconstruction_3D(std::filesystem::path p1, std::filesystem::path p2,
    std::filesystem::path p3, std::filesystem::path p4,
    std::filesystem::path p5)
{
    _5vues.push_back(Vue(p1));
    _5vues.push_back(Vue(p2));
    _5vues.push_back(Vue(p3));
    _5vues.push_back(Vue(p4));
    _5vues.push_back(Vue(p5));
}

Eigen::Vector3d Reconstruction_3D::triangulation_DLT(const std::vector<Eigen::Vector2d>& observations_2D)
{
    // Sécurité : vérifier qu'on a bien un point 2D pour chaque vue
    if (observations_2D.size() != _5vues.size()) {
        std::cerr << "Erreur: Le nombre d'observations 2D ne correspond pas au nombre de matrices de projection." << std::endl;
        return Eigen::Vector3d::Zero();
    }

    int N = _5vues.size(); // Ici N = 5

    // Matrice globale A de taille (2N) x 4, allouée dynamiquement via MatrixXd
    Eigen::MatrixXd A(2 * N, 4);

    // Construction de la matrice A (empilement des sous-matrices)
    for (int i = 0; i < N; ++i) {
        // Récupération de la matrice P de la vue i
        Eigen::Matrix<double, 3, 4> P = _5vues[i].get_Projec();

        // Coordonnées du pixel observé sur la vue i
        double u = observations_2D[i].x();
        double v = observations_2D[i].y();

        // Remplissage des 2 lignes correspondant à cette vue
        // row(0) = p1^T, row(1) = p2^T, row(2) = p3^T
        A.row(2 * i) = v * P.row(2) - P.row(1);
        A.row(2 * i + 1) = P.row(0) - u * P.row(2);
    }

    // Résolution par SVD (Décomposition en valeurs singulières)
    // ComputeFullV est requis pour extraire la matrice V complète
    Eigen::JacobiSVD<Eigen::MatrixXd> svd(A, Eigen::ComputeFullV);

    // La solution X_homo est la dernière colonne de la matrice V
    Eigen::Vector4d X_homo = svd.matrixV().col(3);

    // Passage des coordonnées homogènes (4D) aux coordonnées cartésiennes (3D) réelles
    Eigen::Vector3d point_3D_final;
    point_3D_final << X_homo(0) / X_homo(3),
        X_homo(1) / X_homo(3),
        X_homo(2) / X_homo(3);

    // Stockage en attribut et retour du point
    _points3D_reconstruits.push_back(point_3D_final);

    return point_3D_final;
}


Eigen::Vector3d Reconstruction_3D::triangulation_DLT(const std::vector<Observationvue>& observations)
{
    if (observations.size() < 2) {
        std::cerr << "Erreur : Au moins 2 vues sont nécessaires pour trianguler un point 3D." << std::endl;
        return Eigen::Vector3d::Zero();
    }

    const int K = static_cast<int>(observations.size());
    Eigen::MatrixXd A(2 * K, 4);

    for (int i = 0; i < K; ++i) {
        const int idx = observations[i].vue_index;
        if (idx < 0 || idx >= static_cast<int>(_5vues.size())) {
            std::cerr << "Erreur : Indice de vue hors limites (" << idx << ")." << std::endl;
            return Eigen::Vector3d::Zero();
        }

        const Eigen::Matrix<double, 3, 4> P = _5vues[idx].get_Projec();
        const double u = observations[i].pixel.x();
        const double v = observations[i].pixel.y();

        A.row(2 * i) = v * P.row(2) - P.row(1);
        A.row(2 * i + 1) = P.row(0) - u * P.row(2);
    }

    Eigen::JacobiSVD<Eigen::MatrixXd> svd(A, Eigen::ComputeFullV);
    Eigen::Vector4d X_homo = svd.matrixV().col(3);

    Eigen::Vector3d point_3D_final = X_homo.head<3>() / X_homo(3);
    _points3D_reconstruits.push_back(point_3D_final);

    return point_3D_final;
}

const std::vector<Vue>& Reconstruction_3D::get_5vues() const
{
    return _5vues;
}
