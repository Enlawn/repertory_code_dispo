#include "Objet_3D.h"

void Objet_3D::add_point(const Eigen::Vector3d& point, const std::string& label)
{
    _pointS.push_back({ label, point });
}

std::vector<Eigen::Vector3d> Objet_3D::get_point() const
{
    std::vector<Eigen::Vector3d> coords_seules;
    coords_seules.reserve(_pointS.size());
    for (const auto& pt : _pointS) {
        coords_seules.push_back(pt.coords);
    }
    return coords_seules;
}

const std::vector<Point3D_Labelise>& Objet_3D::get_point_labelise() const
{
    return _pointS;
}