#pragma once
#include "Vue.h"
#include "Donnee_reelle.h"

class Reprojection
{
public:
	Eigen::Vector2d vue_projeter(const Eigen::Vector3d& point3D, const Vue& vue) const;
	std::vector<Eigen::Vector2d> projeter_5vues(const Eigen::Vector3d& point3D, const std::vector<Vue>& vues) const;

	double calc_reprojection_error(const Eigen::Vector3d& point_3D_estime, const std::vector<Eigen::Vector2d>& points2D_vues
		, const std::vector<Vue>& vues) const;

	// surcharge pour données réelles
	double calc_reprojection_error(const Eigen::Vector3d& point_3D_estime,
		const std::vector<Observationvue>& observations,
		const std::vector<Vue>& vues) const;
};

