#include "Donnee_reelle.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

Donnee_reelle::Donnee_reelle(const std::filesystem::path& jsonpath)
{
    std::ifstream fichier(jsonpath);
    if (!fichier.is_open()) {
        throw std::runtime_error("Erreur : Impossible d'ouvrir le fichier d'annotations : " + jsonpath.string());
    }

    nlohmann::json data = nlohmann::json::parse(fichier);
    fichier.close();

    _nb_vues = data.value("nb_vues", 5);

    for (auto& [label, vues_map] : data["landmarks"].items()) {
        annotation lm;
        lm.label_point = label;

        for (auto& [vue_id_str, coords] : vues_map.items()) {
            // Un point marqué "missing" ou "undefined" dans 3D Slicer est exporté à null : on l'ignore
            if (coords.is_null()) {
                continue;
            }

            Observationvue obs;
            obs.vue_index = std::stoi(vue_id_str);
            obs.pixel = Eigen::Vector2d(
                coords["u"].get<double>(),
                coords["v"].get<double>()
            );
            lm.observations.push_back(obs);
        }

        _annot.push_back(lm);
    }

}
