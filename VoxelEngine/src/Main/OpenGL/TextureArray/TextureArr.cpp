#include "pch.h"
#include "TextureArr.h"

#include "Main/Core/Log.h"

#include "stb_image/stb_image.h"

#include "glad/glad.h"

namespace Dark {

	TextureArr::TextureArr(std::vector<std::string> filePaths, int constTexDimW, int constTexDimH) {

		size_t layer_count{ filePaths.size() };

		glGenTextures(1, &m_RendererID);
		glBindTexture(GL_TEXTURE_2D_ARRAY, m_RendererID);

		glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, constTexDimW, constTexDimH, layer_count, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

		//loading textures to as sub images in the big 2d texture array
		for (size_t i{}; i < filePaths.size(); i++) {

			unsigned char* imgData{ getImageData(filePaths.at(i)) };

			if (imgData) {

				glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, static_cast<int>(i), constTexDimW, constTexDimH, 1, GL_RGBA, GL_UNSIGNED_BYTE, imgData);

				stbi_image_free(imgData);

			}

		}

	}

	TextureArr::~TextureArr() {
		glDeleteTextures(1, &m_RendererID);
	}

	void TextureArr::Bind(int slot) const {
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D_ARRAY, m_RendererID);
	}

	void TextureArr::UnBind() const {
		glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
	}

	unsigned char* TextureArr::getImageData(const std::string& filePath) {

		unsigned char* data{ nullptr };

		if (filePath.empty()) {
			CORE_LOG_ERROR("EMPTY FILE PATH!");
			return data;
		}

		stbi_set_flip_vertically_on_load(1);

		data = stbi_load(filePath.c_str(), &m_Width, &m_Height, &m_BPP, 4);

		if (!data) {

			std::stringstream ss;

			ss << "FAILED TO LOAD IMAGE -> FILEPATH::" << filePath;

			CORE_LOG_ERROR(ss.str());

			return nullptr;
		}

		return data;

	}
}