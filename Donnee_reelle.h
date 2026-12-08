#pragma once

#include <Eigen/Dense>
#include <string>
#include <vector>
#include <filesystem>

struct Observationvue
{
	int vue_index;
	Eigen::Vector2d pixel;
};

struct annotation
{
	std::string label_point;
	std::vector<Observationvue> observations;
};

class Donnee_reelle
{
public:
	// Charge directement les 5 fichiers .mrk.json bruts de 3D Slicer
	// spacing_mm_par_px = 1.0 par défaut pour des PNG (0.278875 si DICOM natif)
	Donnee_reelle(const std::filesystem::path& mrk_v1,
		const std::filesystem::path& mrk_v2,
		const std::filesystem::path& mrk_v3,
		const std::filesystem::path& mrk_v4,
		const std::filesystem::path& mrk_v5,
		double spacing_mm_par_px = 1.0);

	// Surcharge générique pour un vecteur de N fichiers .mrk.json
	Donnee_reelle(const std::vector<std::filesystem::path>& chemins_mrk,
		double spacing_mm_par_px = 1.0);

	~Donnee_reelle() = default;

	inline const std::vector<annotation>& get_annot() const { return _annot; }
	inline int get_nbvue() const { return _nb_vues; }

	// Filtre les repères utilisables en triangulation (>= 2 vues visibles)
	std::vector<annotation> get_annot_triangulables() const;

	// Affichage de contrôle dans la console
	void afficher_resume() const;

private:
	void charger_mrk_vues(const std::vector<std::filesystem::path>& chemins_mrk,
		double spacing_mm_par_px);

	int _nb_vues = 0;
	std::vector<annotation> _annot;
};