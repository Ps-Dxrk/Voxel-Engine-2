#pragma once

namespace Dark {

	class Texture {

	private:
		uint32_t m_RendererID{};

		int m_Width{}, m_Height{}, m_BPP{};

	public:

		Texture(const std::string& FP);
		~Texture();

		void Bind(uint32_t texLoc = 0) const;
		void UnBind() const;

	private:

		unsigned char* ParseFile(const std::string& FP);

	};


}
