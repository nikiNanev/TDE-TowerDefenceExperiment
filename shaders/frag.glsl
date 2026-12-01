#version 430 core
precision mediump float;

in vec2 TexCoord;

out vec4 FragColor;

uniform vec4 u_color;

uniform vec2 pos;
uniform vec2 u_resolution;
uniform uint imouse_clicked_left;
uniform uint imouse_clicked_right;

uniform float u_time;

uniform uint rotate_counter;

#define PI 3.14159265359

uniform sampler2D image;

vec2 rot_texture(vec2 uv, float angle)
{
	float s = sin(angle);
	float c = cos(angle);
	mat2 rot = mat2(c, -s, s, c);
	uv = rot * uv;

	return uv;
}

void main()
{
	vec2 st = gl_FragCoord.xy / u_resolution;
	float aspect = u_resolution.x / u_resolution.y;

	st = st * 4.0 - 2.0;
	st *= aspect;

	vec2 uv = TexCoord;
	uv -= .5;

	float angle = 90. * (PI / 180.);

	angle = angle * float(rotate_counter);

	uv = rot_texture(uv, angle);

	uv += .5;

	float alpha = .95;
	vec3 color = vec3(255.0/155.0, 0.0, 255.0/180.0);

	vec2 lines[4] =
	{
		vec2(clamp(st.x, -1., 1.), 0.),
		vec2(clamp(st.x, -2., -1.), 0.),
		vec2(clamp(st.x, -1., 1.), 0.5),
		vec2(clamp(st.x, -2., -1.), 0.5)
	};

	float line = 0.;

	if(imouse_clicked_left == 1)
	{
		if(imouse_clicked_right == 1)
		{
			line = length(st - lines[0]);

		}
		else if(imouse_clicked_right == 0)
		{
			line = length(st - lines[1]);
		}
	}	
	else if(imouse_clicked_left == 0)
	{
		if(imouse_clicked_right == 1)
		{
			line = length(st - lines[2]);
		}
		else if(imouse_clicked_right == 0)
		{
			line = length(st - lines[3]);
		}
	}

	vec3 col = vec3(0.);

	col += smoothstep(0.01, 0., line);

	uv *= vec2(4. * aspect, 4.);

	if(imouse_clicked_left == 1 && imouse_clicked_right == 1)
	{
		uv -= vec2(1.505, 1. + (0.5 + 0.5 * sin(u_time*4.) * 1.2));
	}
	else
	{
		uv -= vec2(1.505, 1.);
	}

	col += mix(col, texture(image, uv).xyz, texture(image, uv).a);
	FragColor = vec4(col, alpha);//vec4(texture(image, st).xyz, alpha);
}

