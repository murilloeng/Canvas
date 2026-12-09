#version 460 core

out vec4 fragment_color;

in vec4 geometry_color;
in vec3 geometry_normal;
in vec3 geometry_position;

const uint n_max = 16;

struct Light
{
	vec4 m_color;
	vec4 m_vector;
};

layout(std140, binding = 0) uniform camera { mat4 view, projection; };
layout(std140, binding = 3) uniform lights { vec4 ambient; uvec4 counters; Light points[n_max]; Light directions[n_max]; };

void main(void)
{
	//data
	const uint n_points = counters[0];
	const uint n_directions = counters[1];
	const vec3 vc = normalize(inverse(view)[2].xyz);
	const vec3 vn = dot(geometry_normal, vc) < 0 ? -geometry_normal : geometry_normal;
	//alpha
	fragment_color.a = geometry_color.a;
	//ambient
	fragment_color.rgb = geometry_color.rgb * ambient.rgb;
	//direction
	for(uint i = 0; i < n_directions; i++)
	{
		const float dd = dot(vn, normalize(directions[i].m_vector.xyz));
		if(dd > 0)
		{
			fragment_color.rgb += dd * geometry_color.rgb * directions[i].m_color.rgb;
		}
	}
	//point
	for(uint i = 0; i < n_points; i++)
	{
		const float rp = length(points[i].m_vector.xyz - geometry_position);
		const float dp = dot(vn, normalize(points[i].m_vector.xyz - geometry_position));
		if(dp > 0)
		{
			fragment_color.rgb += dp * geometry_color.rgb * points[i].m_color.rgb / rp / rp;
		}
	}
}