#include "Scene.h"

void Scene::Render(Framebuffer& framebuffer, Camera& camera)
{
    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            // TODO: Convert pixel coordinates to UV coordinates.
            float u = (x + 0.5f) / framebuffer.GetWidth();
            float v = 1 - ((y + 0.5f) / framebuffer.GetHeight());
            glm::vec2 uv{ u, v };

            // TODO: Generate a ray using the camera.
            Ray ray = camera.GetRay(uv);

            HitRecord record;
            bool hit = false;
            float closestT = 1000.0f;
            for (auto& object : m_objects)
            {
                if (object->Hit(ray, 0, closestT, record))
                {
                    closestT = record.t;
                    hit = true;
                }
            }
            // TODO: Calculate the color returned by the ray.
            glm::vec3 color = (hit) ? record.color : GetSkyColor(ray);

            // TODO: Set the framebuffer pixel to the color.
            framebuffer.SetPixel(x, y, color);
        }
    }
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
	m_objects.push_back(std::move(object));
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    // TODO: Normalize the ray direction.
    // TODO: Remap the vertical direction to a range of 0 to 1.
    float t = (glm::normalize(ray.direction).y + 1) * 0.5;

    // TODO: Return the interpolated color.
    return glm::mix(m_skyBottom, m_skyTop, t);
}
