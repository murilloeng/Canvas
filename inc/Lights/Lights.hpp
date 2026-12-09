#pragma once

//std
#include <vector>

//canvas
#include "Canvas/inc/Math/vec3.hpp"

#include "Canvas/inc/Colors/Color.hpp"

#include "Canvas/inc/Buffers/UBO.hpp"
#include "Canvas/inc/Shaders/Shader.hpp"

namespace canvas
{
	class Scene;
	namespace lights
	{
		class Point;
		class Ambient;
		class Direction;
	}
}

namespace canvas
{
	namespace lights
	{
		class Lights
		{
		public:
			//constructors
			Lights(Scene*);

			//destructor
			~Lights(void);

			//data
			Point* point(uint32_t) const;
			Ambient* ambient(void) const;
			Direction* direction(uint32_t) const;

			const std::vector<Point*> points(void) const;
			const std::vector<Direction*> directions(void) const;

			//lists
			void add_point(void);
			void add_direction(void);
			void remove_point(uint32_t);
			void remove_direction(uint32_t);

			//update
			void update(void);

		private:
			//data
			static constexpr uint32_t m_max = 16;

			Ambient* m_ambient;
			buffers::UBO m_ubo;
			std::vector<Point*> m_points;
			std::vector<Direction*> m_directions;

			//friends
			friend class canvas::Scene;
		};
	}
}