#include "Plane.h"
#include "Intersection.h"

bool Plane::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    float t = 0.0f;
    // TODO: Test for a ray-sphere intersection.
    if (!Intersection::RayPlane(ray, m_position, m_normal, tMin, tMax, t)) return false;
    // TODO: Populate the hit record.
    hit.t = t;
    hit.point = ray.At(t);
    hit.normal = m_normal;
    hit.material = m_material;

    return true;
}
