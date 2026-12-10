#include "Scene.h"
#include "Random.h"

#include <iostream>

glm::vec3 Scene::Trace(const Ray& ray)
{
    HitRecord record;
    bool hit = false;
    float closestT = 1000.0f;
    for (auto& object : m_objects)
    {
        if (object->Hit(ray, 0.01f, closestT, record))
        {
            closestT = record.t;
            hit = true;
        }
    }
    // TODO: Calculate the color returned by the ray.
    return (hit) ? record.color : GetSkyColor(ray);
}

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples)
{
    // Make sure there is at least one sample.
   // TODO: Set numSamples to the maximum of 1 and numSamples.

    numSamples = glm::max<size_t>(1, numSamples);
    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            // Accumulate the color contributions for this pixel.
            glm::vec3 color{ 0.0f, 0.0f, 0.0f };

            for (size_t i = 0; i < numSamples; i++)
            {
                // Get a random location within the pixel for this sample.
                glm::vec2 offset{ Random::GetFloat(), Random::GetFloat() }; // TODO: Replace with random values.

                // Convert pixel coordinates to normalized UV coordinates.
                float u = (x + offset.x) / framebuffer.GetWidth();
                float v = 1.0f - ((y + offset.y) / framebuffer.GetHeight());
                glm::vec2 uv{ u, v };

                // Generate a ray from the camera through the viewport.
                Ray ray = camera.GetRay(uv);

                // Trace the ray and add its color to the pixel's accumulated color.
                color += Trace(ray); // TODO: Replace with a call to Trace().
            }

            // Average the accumulated sample colors.
            glm::vec3 pixelColor = color; // TODO: Divide color by numSamples.
            color /= (float)numSamples;

            // Set the framebuffer pixel.
            framebuffer.SetPixel(x, y, pixelColor);
        }
        std::cout << "y" << y << std::endl;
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
