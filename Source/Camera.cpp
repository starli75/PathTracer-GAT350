#include "Camera.h"
#include "Ray.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
    Ray ray;

    // TODO: Set the ray origin.
    ray.origin = m_eye;

    // TODO: Calculate the ray direction.
    ray.direction = m_lowerLeft + (m_horizontal * uv.x) + (m_vertical * uv.y) - m_eye;

    return ray;
}

void Camera::CalculateViewport()
{
    // TODO: Calculate the viewport dimensions.
    float viewportHeight = 2.0f;
    float viewportWidth = viewportHeight * m_aspectRatio;

    // TODO: Calculate the horizontal viewport vector.
    m_horizontal = m_right * viewportWidth;

    // TODO: Calculate the vertical viewport vector.
    m_vertical = m_up * viewportHeight;

    // TODO: Calculate the lower-left viewport position.
    m_lowerLeft = m_eye + m_forward - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
}