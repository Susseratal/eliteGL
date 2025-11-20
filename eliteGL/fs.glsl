#version 460 core
out vec4 FragColour;

uniform vec3 customColour;

void main() 
{
	FragColour = vec4(customColour, 1.0f);
}

