#pragma once

namespace Dark {

	class TextureArr
	{

	private:
		uint32_t m_RendererID;

		int m_Width{}, m_Height{}, m_BPP{};

	public:

		TextureArr(std::vector<std::string> filePaths, int constTexDimW, int constTexDimH);
		~TextureArr();

		void Bind(int slot = 0) const;
		void UnBind() const;

	private:
		unsigned char* getImageData(const std::string& filePath);
	};

}