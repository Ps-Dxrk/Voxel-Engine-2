#include "pch.h"
#include "Shader.h"

#include "Main/Core/Log.h"

namespace Dark {

	Shader::Shader(const std::string& filepath)
		: m_filepath(filepath) {

		ShaderSource shaderSource{ ParseShader() };
		m_RendererID = compileShader(shaderSource);

	}

	void Shader::SetUniform1f(const std::string& u_Name, float v) {
		int u_Loc{ getUniformLocation(u_Name) };

		glUniform1f(u_Loc, v);
	}
	void Shader::SetUniform2f(const std::string& u_Name, float v1, float v2) {

		int u_Loc{ getUniformLocation(u_Name) };

		glUniform2f(u_Loc, v1, v2);

	}
	void Shader::SetUniform3f(const std::string& u_Name, float v1, float v2, float v3) {
		int u_Loc{ getUniformLocation(u_Name) };

		glUniform3f(u_Loc, v1, v2, v3);
	}
	void Shader::SetUniform4f(const std::string& u_Name, float v1, float v2, float v3, float v4) {

		int u_Loc{ getUniformLocation(u_Name) };

		glUniform4f(u_Loc, v1, v2, v3, v4);

	}

	void Shader::SetUniform1i(const std::string& u_Name, int v) {
		int u_Loc{ getUniformLocation(u_Name) };

		glUniform1i(u_Loc, v);
	}

	void Shader::SetUniformVec2f(const std::string& u_Name, glm::vec2 vec) {
		int u_Loc{ getUniformLocation(u_Name) };

		glUniform2f(u_Loc, vec.x, vec.y);
	}

	void Shader::SetUniformVec3f(const std::string& u_Name, glm::vec3 vec) {
		int u_Loc{ getUniformLocation(u_Name) };

		glUniform3f(u_Loc, vec.x, vec.y, vec.z);
	}

	void Shader::SetUniformiv(const std::string& u_Name, int* arr, int count) {

		int u_Loc{ getUniformLocation(u_Name) };

		glUniform1iv(u_Loc, count, arr);

	}


	void Shader::SetUniformMatrix4f(const std::string& u_Name, const glm::mat4& mat) {

		int u_Loc{ getUniformLocation(u_Name) };

		glUniformMatrix4fv(u_Loc, 1, GL_FALSE, &mat[0][0]);

	}

	ShaderSource Shader::ParseShader() {

		std::ifstream stream(m_filepath);
		std::array<std::stringstream, 2> ss;
		
		if (!stream.is_open()) {
			std::cout << "Failed to Open File !\n" << std::endl;
			return { "", "" };
		}

		enum ShaderType {
			VERTEX, FRAGMENT
		};

		ShaderType st{};

		std::string line;

		while (std::getline(stream, line)) {

			if (line.find("vertex") != std::string::npos) {
				st = ShaderType::VERTEX;
			}
			else if (line.find("fragment") != std::string::npos) {
				st = ShaderType::FRAGMENT;
			}
			else {
				ss.at(st) << line << "\n";
			}

		}

		stream.close();

		return { ss.at(0).str(), ss.at(1).str() };

	}

	uint32_t Shader::compileShader(const ShaderSource& shaderSource) {

		const char* vertexShaderCode{ shaderSource.vertexShaderSource.c_str() };
		const char* fragmentShaderCode{ shaderSource.fragmentShaderSource.c_str() };

		uint32_t vertShaderID{ glCreateShader(GL_VERTEX_SHADER) };
		glShaderSource(vertShaderID, 1, &vertexShaderCode, 0);
		glCompileShader(vertShaderID);
		CheckShaderError("VERTEX", vertShaderID);

		uint32_t fragShaderID{ glCreateShader(GL_FRAGMENT_SHADER) };
		glShaderSource(fragShaderID, 1, &fragmentShaderCode, 0);
		glCompileShader(fragShaderID);
		CheckShaderError("FRAGMENT", fragShaderID);

		uint32_t shaderProgram{ glCreateProgram() };

		glAttachShader(shaderProgram, vertShaderID);
		glAttachShader(shaderProgram, fragShaderID);
		glLinkProgram(shaderProgram);
		CheckShaderError("PROGRAM", shaderProgram);

		glDeleteShader(vertShaderID);
		glDeleteShader(fragShaderID);

		return shaderProgram;
	}

	void Shader::CheckShaderError(const std::string& shaderType, uint32_t shaderID) {

		int success{};
		int infologlen{};
		char* infoLog{};

		if (shaderType == "PROGRAM") {

			glGetProgramiv(shaderID, GL_LINK_STATUS, &success);
			glGetProgramiv(shaderID, GL_INFO_LOG_LENGTH, &infologlen);

			if (!success) {

				infoLog = (char*)_malloca(infologlen);

				glGetProgramInfoLog(shaderID, infologlen, 0, infoLog);

				std::cout << "ERROR::LINKING::" << shaderType << "::\n" << infoLog << std::endl;

			}

		}

		else {

			glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);
			glGetShaderiv(shaderID, GL_INFO_LOG_LENGTH, &infologlen);

			if (!success) {

				infoLog = (char*)alloca(infologlen);

				glGetShaderInfoLog(shaderID, infologlen, 0, infoLog);

				std::cout << "ERROR::COMPILING::" << shaderType << "::\n" << infoLog << std::endl;

			}
		}

	}

	int Shader::getUniformLocation(const std::string& name) {

		if (m_uniform_location_hash.contains(name)) {
			return m_uniform_location_hash[name];
		}

		int u_Loc{ glGetUniformLocation(m_RendererID, name.c_str()) };


		if (u_Loc < 0) {
			std::stringstream ss;
			ss << "ERROR: Couldn't Find Uniform -> " << name << "\n Make Sure its being Used!";
			CORE_LOG_WARN(ss.str());
		}

		m_uniform_location_hash[name] = u_Loc;

		return u_Loc;

	}

}