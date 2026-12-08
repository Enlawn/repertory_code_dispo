#pragma once
#include "Modelisation_mat.h"


class Vue
{
public:
	Vue(std::filesystem::path path);
	Eigen::Matrix3d get_Kintrin() const;
	Eigen::Vector3d get_treansla() const;
	Eigen::Matrix3d get_Rotat() const;
	Eigen::Matrix<double, 3, 4> get_Projec() const;

private:
	Modelisation_mat _a;
};
