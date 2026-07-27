#shader vertex

#version core 330

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec3 atexCoords;

void main() {

	gl_Position = vec4(aPos, 1.0f);

}

#shader fragment

#version 330 core

out vec4 fragColor;

void main() {
	fragColor = vec4(0.3, 0.3, 0.3, 1.0);
}