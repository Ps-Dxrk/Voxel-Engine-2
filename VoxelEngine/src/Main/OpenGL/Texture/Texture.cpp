#include "pch.h"
#include "Texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image/stb_image.h"

#include "Main/Core/Log.h"

#include "glad/glad.h"

namespace Dark {

	Texture::Texture(const std::string& FP) {

		unsigned char* imageData{ ParseFile(FP) };

		if (imageData) {

			glGenTextures(1, &m_RendererID);
			glBindTexture(GL_TEXTURE_2D, m_RendererID);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_Width, m_Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, imageData);
			glGenerateMipmap(GL_TEXTURE_2D);

			glBindTexture(GL_TEXTURE_2D, 0);

			stbi_image_free(imageData);

		}

	}

	Texture::~Texture() {

		glDeleteTextures(1, &m_RendererID);

	}

	void Texture::Bind(uint32_t texLoc) const {

		glActiveTexture(GL_TEXTURE0 + texLoc);
		glBindTexture(GL_TEXTURE_2D, m_RendererID);
	}

	void Texture::UnBind() const{

		glBindTexture(GL_TEXTURE_2D, 0);

	}

	 unsigned char* Texture::ParseFile(const std::string& FP) {

		 if (FP.empty()) return nullptr;

		 stbi_set_flip_vertically_on_load(1);

		 unsigned char* data{ stbi_load(FP.c_str(), &m_Width, &m_Height, &m_BPP, 4) };

		 if (!data) {

			 std::stringstream ss;

			 ss << "Failed To Load Image! FilePath Given: " << FP;

			 CORE_LOG_ERROR(ss.str());

			 return nullptr;
		 }

		 return data;

	}

}