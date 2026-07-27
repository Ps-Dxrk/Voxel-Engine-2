#include "pch.h"
#include "VoxelData.h"

namespace Dark {

    std::vector<glm::vec3> Cube::vertexCoords{
        //FRONT FACE                
        glm::vec3{0.0f, 0.0f, 1.0f},
        glm::vec3{1.0f, 0.0f, 1.0f},
        glm::vec3{1.0f, 1.0f, 1.0f},
        glm::vec3{0.0f, 1.0f, 1.0f},

        //BACK FACE                   
        glm::vec3{1.0f, 0.0f, 0.0f},
        glm::vec3{0.0f, 0.0f, 0.0f},
        glm::vec3{0.0f, 1.0f, 0.0f},
        glm::vec3{1.0f, 1.0f, 0.0f},

        //LEFT FACE                 
        glm::vec3{0.0f, 0.0f, 0.0f},
        glm::vec3{0.0f, 0.0f, 1.0f},
        glm::vec3{0.0f, 1.0f, 1.0f},
        glm::vec3{0.0f, 1.0f, 0.0f},

        //RIGHT FACE                 
        glm::vec3{1.0f, 0.0f, 1.0f},
        glm::vec3{1.0f, 0.0f, 0.0f},
        glm::vec3{1.0f, 1.0f, 0.0f},
        glm::vec3{1.0f, 1.0f, 1.0f},

        //TOP FACE                   
        glm::vec3{0.0f, 1.0f, 0.0f},
        glm::vec3{1.0f, 1.0f, 1.0f},
        glm::vec3{1.0f, 1.0f, 0.0f},
        glm::vec3{0.0f, 1.0f, 0.0f},

        //BOTTOM FACE                 
        glm::vec3{0.0f, 0.0f, 0.0f},
        glm::vec3{1.0f, 0.0f, 0.0f},
        glm::vec3{1.0f, 0.0f, 1.0f},
        glm::vec3{0.0f, 0.0f, 1.0f},
    };

    std::vector<uint32_t> Cube::indices{
        0,  1,  2,  2,  3,  0,  // Front Face
        4,  5,  6,  6,  7,  4,  // Back Face
        8,  9,  10, 10, 11, 8,  // Left Face
        12, 13, 14, 14, 15, 12, // Right Face
        16, 17, 18, 18, 19, 16, // Top Face
        20, 21, 22, 22, 23, 20  // Bottom Face
    };

    std::vector<glm::vec2> Cube::textureCoords{
        // Front
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f},
        // Back
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f},
        // Left
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f},
        // Right
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f},
        // Top
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f},
        // Bottom
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f}
    };

    std::vector<glm::vec3> Cube::normals{

        glm::vec3{0.0f, 0.0f, 1.0f}, //FRONT

        glm::vec3{0.0f, 0.0f, -1.0f}, //BACK

        glm::vec3{-1.0f, 0.0f, 0.0f}, //LEFT

        glm::vec3{1.0f, 0.0f, 0.0f}, //RIGHT

        glm::vec3{0.0f, 1.0f, 0.0f}, //TOP

        glm::vec3{0.0f, -1.0f, 0.0f}, //BOTTOM

    };

    //texture file path
    std::vector<std::string> Cube::s_TexFilePath{
        "res/Textures/grass_top.png", //layer = 0
        "res/Textures/grass_side.png", //layer = 1
        "res/Textures/dirt.png", //layer = 2
        "res/Textures/stone.png" //layer = 3
    };

}