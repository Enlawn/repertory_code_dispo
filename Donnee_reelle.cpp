#include "Donnee_reelle.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <unordered_map>

Donnee_reelle::Donnee_reelle(const std::filesystem::path& mrk_v1,
	const std::filesystem::path& mrk_v2,
	const std::filesystem::path& mrk_v3,
	const std::filesystem::path& mrk_v4,
	const std::filesystem::path& mrk_v5,
	double spacing_mm_par_px)
{
	std::vector<std::filesystem::path> chemins = { mrk_v1, mrk_v2, mrk_v3, mrk_v4, mrk_v5 };
	this->charger_mrk_vues(chemins, spacing_mm_par_px);
}

Donnee_reelle::Donnee_reelle(const std::vector<std::filesystem::path>& chemins_mrk,
	double spacing_mm_par_px)
{
	this->charger_mrk_vues(chemins_mrk, spacing_mm_par_px);
}

void Donnee_reelle::charger_mrk_vues(const std::vector<std::filesystem::path>& chemins_mrk,
	double spacing_mm_par_px)
{
	if (spacing_mm_par_px <= 0.0) {
		throw std::invalid_argument("Erreur : spacing_mm_par_px doit etre strictement positif.");
	}

	_nb_vues = static_cast<int>(chemins_mrk.size());
	std::unordered_map<std::string, size_t> index_par_label;

	for (size_t vue_idx = 0; vue_idx < chemins_mrk.size(); ++vue_idx) {
		std::ifstream fichier(chemins_mrk[vue_idx]);
		if (!fichier.is_open()) {
			throw std::runtime_error("Erreur : Impossible d'ouvrir le fichier d'annotations : "
				+ chemins_mrk[vue_idx].string());
		}

		nlohmann::json data = nlohmann::json::parse(fichier);
		fichier.close();

		if (!data.contains("markups") || !data["markups"].is_array() || data["markups"].empty()) {
			std::cerr << "Avertissement : Champ 'markups' absent dans " << chemins_mrk[vue_idx] << std::endl;
			continue;
		}

		const auto& markup = data["markups"][0];
		const std::string coord_sys = markup.value("coordinateSystem", "LPS");
		const double signe_xy = (coord_sys == "RAS") ? -1.0 : 1.0;

		if (!markup.contains("controlPoints") || !markup["controlPoints"].is_array()) {
			continue;
		}

		for (const auto& cp : markup["controlPoints"]) {
			if (cp.value("positionStatus", "undefined") != "defined") {
				continue;
			}

			if (!cp.contains("position") || !cp["position"].is_array() || cp["position"].size() < 2) {
				continue;
			}

			const std::string label = cp.value("label", "");
			if (label.empty()) {
				continue;
			}

			const double u = (signe_xy * cp["position"][0].get<double>()) / spacing_mm_par_px;
			const double v = (signe_xy * cp["position"][1].get<double>()) / spacing_mm_par_px;

			Observationvue obs;
			obs.vue_index = static_cast<int>(vue_idx);
			obs.pixel = Eigen::Vector2d(u, v);

			auto it = index_par_label.find(label);
			if (it == index_par_label.end()) {
				annotation lm;
				lm.label_point = label;
				lm.observations.push_back(obs);

				index_par_label[label] = _annot.size();
				_annot.push_back(lm);
			}
			else {
				_annot[it->second].observations.push_back(obs);
			}
		}
	}
}

std::vector<annotation> Donnee_reelle::get_annot_triangulables() const
{
	std::vector<annotation> valides;
	for (const auto& lm : _annot) {
		if (lm.observations.size() >= 2) {
			valides.push_back(lm);
		}
	}
	return valides;
}

void Donnee_reelle::afficher_resume() const
{
	std::cout << "\n=== Resume des donnees reelles (" << _annot.size() << " reperes) ===\n";
	for (const auto& lm : _annot) {
		std::cout << "- " << lm.label_point << " (" << lm.observations.size() << " vues) :\n";
		for (const auto& obs : lm.observations) {
			std::cout << "    Vue " << (obs.vue_index + 1)
				<< " -> u = " << obs.pixel.x()
				<< " px, v = " << obs.pixel.y() << " px\n";
		}
	}
}