//std
#include <cstring>
#include <algorithm>

//OpenGL
#ifdef _WIN32
#include <Windows.h>
#endif
#include <GL/gl.h>

//canvas
#include "Canvas/inc/Scene/Scene.hpp"

#include "Canvas/inc/Lights/Point.hpp"
#include "Canvas/inc/Lights/Lights.hpp"
#include "Canvas/inc/Lights/Ambient.hpp"
#include "Canvas/inc/Lights/Direction.hpp"

namespace canvas
{
	namespace lights
	{
		//constructor
		Lights::Lights(Scene* scene) : m_ambient(new Ambient)
		{
			m_ubo.bind_base(3);
			m_ubo.transfer((8 + 16 * m_max) * sizeof(float), nullptr);
		}

		//destructor
		Lights::~Lights(void)
		{
			delete m_ambient;
			for(Point* point : m_points) delete point;
			for(Direction* direction : m_directions) delete direction;
		}

		//data
		Ambient* Lights::ambient(void) const
		{
			return m_ambient;
		}
		Point* Lights::point(uint32_t index) const
		{
			return m_points[index];
		}
		Direction* Lights::direction(uint32_t index) const
		{
			return m_directions[index];
		}

		const std::vector<Point*> Lights::points(void) const
		{
			return m_points;
		}
		const std::vector<Direction*> Lights::directions(void) const
		{
			return m_directions;
		}

		//lists
		void Lights::add_point(void)
		{
			m_points.push_back(new Point);
		}
		void Lights::add_direction(void)
		{
			m_directions.push_back(new Direction);
		}
		void Lights::remove_point(uint32_t index)
		{
			delete m_points[index];
			m_points.erase(m_points.begin() + index);
		}
		void Lights::remove_direction(uint32_t index)
		{
			delete m_directions[index];
			m_directions.erase(m_directions.begin() + index);
		}

		//update
		void Lights::update(void)
		{
			//data
			float data[8 + 16 * m_max] = {0};
			const uint32_t np = std::min(uint32_t(m_points.size()), m_max);
			const uint32_t nd = std::min(uint32_t(m_directions.size()), m_max);
			//ambient
			const Color ca = m_ambient->color();
			for(uint32_t i = 0; i < 3; i++) data[i] = ca[i];
			//counters
			memcpy(data + 4, &np, sizeof(uint32_t));
			memcpy(data + 5, &nd, sizeof(uint32_t));
			//points
			for(uint32_t i = 0; i < np; i++)
			{
				const Color cp = m_points[i]->color();
				const vec3 xp = m_points[i]->position();
				for(uint32_t j = 0; j < 3; j++) data[8 + 8 * i + j + 0] = cp[j];
				for(uint32_t j = 0; j < 3; j++) data[8 + 8 * i + j + 4] = xp[j];
			}
			//directions
			for(uint32_t i = 0; i < nd; i++)
			{
				const Color cd = m_directions[i]->color();
				const vec3 vd = m_directions[i]->direction();
				for(uint32_t j = 0; j < 3; j++) data[8 + 8 * m_max + 8 * i + j + 0] = cd[j];
				for(uint32_t j = 0; j < 3; j++) data[8 + 8 * m_max + 8 * i + j + 4] = vd[j];
			}
			//transfer
			m_ubo.transfer(0, sizeof(data), data);
		}
	}
}