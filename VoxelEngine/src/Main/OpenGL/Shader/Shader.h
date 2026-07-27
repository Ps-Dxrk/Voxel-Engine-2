#pragma once

#include "glad/glad.h"

namespace Dark {

	struct ShaderSource {
		std::string vertexShaderSource{};
		std::string fragmentShaderSource{};
	};

	class Shader
	{

	private:
		uint32_t m_RendererID{};

		std::string m_filepath{};

		std::unordered_map<std::string, int> m_uniform_location_hash{};

	public:
		Shader(const std::string& filepath);

		inline void Bind() const{ glUseProgram(m_RendererID); }
		inline void UnBind() const{ glUseProgram(0); }

		//TODO: uniform functions
		void SetUniform1f(const std::string& u_Name, float v);
		void SetUniform2f(const std::string& u_Name, float v1, float v2);
		void SetUniform3f(const std::string& u_Name, float v1, float v2, float v3);
		void SetUniform4f(const std::string& u_Name, float v1, float v2, float v3, float v4);

		void SetUniform1i(const std::string& u_Name, int v);

		void SetUniformVec2f(const std::string& u_Name, glm::vec2 vec);

		void SetUniformVec3f(const std::string& u_Name, glm::vec3 vec);

		void SetUniformiv(const std::string& u_Name, int* arr, int count);

		void SetUniformMatrix4f(const std::string& u_Name, const glm::mat4& mat);

	private:

		ShaderSource ParseShader();
		uint32_t compileShader(const ShaderSource& shaderSource);
		void CheckShaderError(const std::string& shaderType, uint32_t shaderID);

		//uniform location get
		int getUniformLocation(const std::string& name);

	};

}

