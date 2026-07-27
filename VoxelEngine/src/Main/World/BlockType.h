#pragma once

#define uint8_t unsigned char

namespace Dark {

	enum BlockType : uint8_t {
		AIR = 0,
		GRASS,
		DIRT,
		STONE
	};

}