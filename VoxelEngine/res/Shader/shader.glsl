#shader vertex

#version 330 core

vec3 FindNormal(uint faceID){
	if(faceID == 0u) return vec3(0.0f, 0.0f, 1.0f);
	else if(faceID == 1u) return vec3(0.0f, 0.0f, -1.0f);
	else if(faceID == 2u) return vec3(-1.0f, 0.0f, 0.0f);
	else if(faceID == 3u) return vec3(1.0f, 0.0f, 0.0f);
	else if(faceID == 4u) return vec3(0.0f, 1.0f, 0.0f);
	else if(faceID == 5u) return vec3(0.0f, -1.0f, 0.0f);
	else return vec3(0.0f, 0.0f, 0.0f);
}

layout(location = 0) in uint aPackData;

uniform mat4 u_MVP;
uniform vec2 u_ChunkPos;

out vec3 Normal;
out vec3 texCoords;

const vec3 faceVertexOffset[24] = vec3[24](
	//front face
	vec3(0.0f, 0.0f, 1.0f), vec3(1.0f, 0.0f, 1.0f), vec3(1.0f, 1.0f, 1.0f), vec3(0.0f, 1.0f, 1.0f),

	//back face
	vec3(1.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 1.0f, 0.0f), vec3(1.0f, 1.0f, 0.0f),

	//left face
	vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 1.0f), vec3(0.0f, 1.0f, 1.0f), vec3(0.0f, 1.0f, 0.0f),

	//right face
	vec3(1.0f, 0.0f, 1.0f), vec3(1.0f, 0.0f, 0.0f), vec3(1.0f, 1.0f, 0.0f), vec3(1.0f, 1.0f, 1.0f),

	//top face
	vec3(0.0f, 1.0f, 1.0f), vec3(1.0f, 1.0f, 1.0f), vec3(1.0f, 1.0f, 0.0f), vec3(0.0f, 1.0f, 0.0f),

	//bottom face
	vec3(0.0f, 0.0f, 0.0f), vec3(1.0f, 0.0f, 0.0f), vec3(1.0f, 0.0f, 1.0f), vec3(0.0f, 0.0f, 1.0f)
);

const uint cornerLUT[4] = uint[4](
	0u, 1u, 3u, 2u
);

void main() {

	uint x = (aPackData & 15u);
	uint y = (aPackData >> 4u) & 255u;
	uint z = (aPackData >> 12u) & 15u;
	uint u = (aPackData >> 16u) & 1u;
	uint v = (aPackData >> 17u) & 1u;
	uint w = (aPackData >> 18u) & 255u;
	uint faceID = (aPackData >> 26u) & 7u;

	//vec3 BlockPos = vec3(float(x) + float(xOff) + u_ChunkPos.x, float(y) + float(yOff), float(z) + float(zOff) + u_ChunkPos.y);

	uint corner = cornerLUT[v * 2u + u];

	vec3 BlockPos = vec3(float(x) + u_ChunkPos.x, float(y), float(z) + u_ChunkPos.y) + faceVertexOffset[faceID * 4u + corner];

	gl_Position = u_MVP * vec4(BlockPos, 1.0f);
	Normal = FindNormal(faceID);
	texCoords = vec3(float(u), float(v), float(w));

}

#shader fragment

#version 330 core

layout(early_fragment_test) in;

struct Light {
	vec3 direction;

	vec3 ambient;
	vec3 diffuse;
};

uniform sampler2DArray u_Textures;
uniform Light light;

in vec3 Normal;
in vec3 texCoords;

out vec4 FragColor;

void main() {

	vec3 textureColor = texture(u_Textures, texCoords).rgb;

	vec3 ambient = light.ambient * textureColor;

	//diffuse
	vec3 norm = normalize(Normal);
	vec3 lightDir = normalize(-light.direction);
	float diff = max(dot(lightDir, norm), 0.0f);
	vec3 diffuse = diff * light.diffuse * textureColor;

	vec3 result = ambient + diffuse;

	FragColor = vec4(result, 1.0f);

}