#include <iostream>
#include <Eigen/Dense>
#include "Modelisation_mat.h"
#include <filesystem>  
#include "path_to_json_function.h"
#include "Vue.h"
#include "Reconstruction_3D.h"
#include "Reprojection.h"
#include "Simulation.h"

int main() {

	// oui les nom des variables sont mauvais, j'ai juste repris le code que j'avais dans un précédent projet ^^
	// test unitaire classique pour vérifier le bon fonctionnement du bazar que j'écris

	//std::filesystem::path p1;
	//std::filesystem::path p2;
	//std::filesystem::path p3;
	//std::filesystem::path p4;
	//std::filesystem::path p5;
	//Pathimagev2 = path_json_function();


	//Modelisation_mat vue_1(p1);


	//std::cout <<"cols =	"		<< vue_1.get_cols()		<< std::endl;
	//std::cout <<"CRAN_CAUD = "	<< vue_1.get_crancaud()	<< std::endl;
	//std::cout <<"Dsd = "		<< vue_1.get_dsd()		<< std::endl;
	//std::cout <<"Dsp = "		<< vue_1.get_dsp()		<< std::endl;
	//std::cout <<"RAO_LAO = "	<< vue_1.get_raolao()	<< std::endl;
	//std::cout <<"Ipsxy = "		<< vue_1.get__Ipsxy()	<< std::endl;
	//std::cout <<"rows =	"		<< vue_1.get_rows()		<< std::endl;

	//std::cout << "intrinseque = \n "	<< vue_1.get_K() << std::endl;
	//std::cout << "translation = \n "	<< vue_1.get_t() << std::endl;
	//std::cout << "rotation = \n "		<< vue_1.get_R() << std::endl;
	//std::cout << "Projection = \n "		<< vue_1.get_P() << std::endl;


	std::filesystem::path p1 = R"(C:\Users\abder\Documents\3.Cours_etude\Master2_Imagerie\Projet\MI_1\param.json)";
	std::filesystem::path p2 = R"(C:\Users\abder\Documents\3.Cours_etude\Master2_Imagerie\Projet\MI_2\param.json)";
	std::filesystem::path p3 = R"(C:\Users\abder\Documents\3.Cours_etude\Master2_Imagerie\Projet\MI_3\param.json)";
	std::filesystem::path p4 = R"(C:\Users\abder\Documents\3.Cours_etude\Master2_Imagerie\Projet\MI_4\param.json)";
	std::filesystem::path p5 = R"(C:\Users\abder\Documents\3.Cours_etude\Master2_Imagerie\Projet\MI_5\param.json)";

	Vue ML1(p1);
	//std::cout <<"\n \n \n"<< ML1.get_Projec();

	Vue ML2(p2);
	//std::cout << "\n \n \n" << ML2.get_Projec();

	Vue ML3(p3);
	//std::cout << "\n \n \n" << ML3.get_Projec();

	Vue ML4(p4);
	//std::cout << "\n \n \n" << ML4.get_Projec();

	Vue ML5(p5);
	//std::cout << "\n \n \n" << ML5.get_Projec();

	Reconstruction_3D a(p1, p2, p3, p4, p5);

	




	/*
	//=============================================
	// 1. On regroupe tes 5 vues déjà créées dans un vecteur pour les passer à Reprojection
	std::vector<Vue> liste_vues = { ML1, ML2, ML3, ML4, ML5 };

	// 2. ON INVENTE UN POINT 3D (notre "Vérité Terrain" en millimètres, proche du centre (0,0,0))
	Eigen::Vector3d point3D_secret(15.0, -10.0, 25.0);

	// 3. ON TESTE REPROJECTION : on calcule où ce point 3D se projette en 2D sur les 5 capteurs
	Reprojection outil_reproj;
	std::vector<Eigen::Vector2d> faux_points_2D = outil_reproj.projeter_5vues(point3D_secret, liste_vues);

	std::cout << "\n--- Points 2D simules (u, v) sur les 5 vues ---\n";
	for (size_t i = 0; i < faux_points_2D.size(); ++i) {
		std::cout << "Vue " << i + 1 << " : u = " << faux_points_2D[i].x()
			<< " px, v = " << faux_points_2D[i].y() << " px\n";
	}

	// 4. ON TESTE RECONSTRUCTION_3D : on lui donne uniquement les 5 points 2D (sans lui donner point3D_secret !)
	Eigen::Vector3d point3D_retrouve = a.triangulation_DLT(faux_points_2D);

	std::cout << "\n--- Verification du resultat 3D ---\n";
	std::cout << "Point 3D secret de depart : " << point3D_secret.transpose() << "\n";
	std::cout << "Point 3D retrouve par DLT : " << point3D_retrouve.transpose() << "\n";

	// Verification de l'erreur de reprojection en pixels
	double erreur_px = outil_reproj.calc_reprojection_error(point3D_retrouve, faux_points_2D, liste_vues);
	std::cout << "Erreur moyenne de reprojection : " << erreur_px << " pixels\n";
	*/


	//==================================================================================
	std::vector<Vue> liste_vues = { ML1, ML2, ML3, ML4, ML5 };
	Reprojection outil_reproj;
	Simulation outil_simu;

	//Génération aléatoire d'un point 3D dans le volume du coeur
	Eigen::Vector3d point3D_vrai = outil_simu.generer_point_3D_coeur();

	//Projection 2D parfaite sur les 5 vues
	std::vector<Eigen::Vector2d> pts2D_parfaits = outil_reproj.projeter_5vues(point3D_vrai, liste_vues);

	//Ajout d'un bruit gaussien de 1.5 pixels pour simuler l'imprécision d'annotation
	std::vector<Eigen::Vector2d> pts2D_bruites = outil_simu.bruiter_points_2D(pts2D_parfaits, 1.5);
	//
	Eigen::Vector3d point3D_estime = a.triangulation_DLT(pts2D_bruites);
	Eigen::Vector3d point3D_estime_ssbruit = a.triangulation_DLT(pts2D_parfaits);


	//Analyse des erreurs
	double erreur_3D_mm = (point3D_vrai - point3D_estime).norm();
	double erreur_reproj_px = outil_reproj.calc_reprojection_error(point3D_estime, pts2D_bruites, liste_vues);

	double erreur_3D_mm_ssbruit = (point3D_vrai - point3D_estime_ssbruit).norm();
	double erreur_reproj_px_ssbruit = outil_reproj.calc_reprojection_error(point3D_estime_ssbruit, pts2D_parfaits, liste_vues);

	std::cout << "\n--- Test avec Simulation anatomique point avec bruit (1.5 px) ---\n";
	std::cout << "Point 3D Vrai (mm)      : " << point3D_vrai.transpose() << "\n";
	std::cout << "Point 3D Reconstruit    : " << point3D_estime.transpose() << "\n";
	std::cout << "Erreur 3D euclidienne   : " << erreur_3D_mm << " mm\n";
	std::cout << "Erreur de reprojection  : " << erreur_reproj_px << " pixels\n";

	std::cout << "\n--- Test avec Simulation anatomique points parfait ---\n";
	std::cout << "Point 3D Vrai (mm)      : " << point3D_vrai.transpose() << "\n";
	std::cout << "Point 3D Reconstruit    : " << point3D_estime_ssbruit.transpose() << "\n";
	std::cout << "Erreur 3D euclidienne   : " << erreur_3D_mm_ssbruit << " mm\n";
	std::cout << "Erreur de reprojection  : " << erreur_reproj_px_ssbruit << " pixels\n";
	return 0;
}