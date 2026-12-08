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
	Donnee_reelle(const std::filesystem::path& jsonpath);
	~Donnee_reelle() = default;

	inline const std::vector<annotation>& get_annot() const { return _annot; }
	inline const int get_nbvue() const { return _nb_vues; }

private:
	int _nb_vues;
	std::vector<annotation> _annot;
};

