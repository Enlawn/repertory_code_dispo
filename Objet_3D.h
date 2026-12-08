#pragma once
#include <Eigen/Dense>
#include <string>
#include <vector>

struct Point3D_Labelise {
	std::string label;
	Eigen::Vector3d coords;
};


class Objet_3D
{
public:
	Objet_3D() = default;
	void add_point(const Eigen::Vector3d& point, const std::string &label = "");
	std::vector<Eigen::Vector3d> get_point() const;
	const std::vector<Point3D_Labelise>& get_point_labelise() const;

private:
	std::vector<Point3D_Labelise> _pointS;
};