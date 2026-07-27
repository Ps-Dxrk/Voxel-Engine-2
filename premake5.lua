workspace "VoxelEngine(C++)"
    architecture "x64"

    configurations {

        "Debug",
        "Release",
        "Dist"

    }

    filter "system:windows"
        buildoptions { "/utf-8" }
    filter {}

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

include "VoxelEngine/vendor/ImGUI"

project "VoxelEngine" 
    location "VoxelEngine"
    kind "ConsoleApp"
    language "C++"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    pchheader "pch.h"
    pchsource "%{prj.name}/src/pch.cpp" 

    files {
        "%{prj.name}/src/**.h",
        "%{prj.name}/src/**.cpp",
        "%{prj.name}/src/**.c"
    }
    
    postbuildcommands {
        "{COPYDIR} %{prj.location}/res %{cfg.targetdir}/res"
    }

    includedirs {
        "%{prj.name}/src",
        "%{prj.name}/vendor/includes",
        "%{prj.name}/vendor/ImGUI/includes"
    }

    libdirs {
        "%{prj.name}/vendor/lib"
    }

    links {
        "glfw3.lib",
        "opengl32.lib",
        "ImGui.lib"
    }

    filter "system:windows"
        cppdialect "C++23"
        staticruntime "Off"
        systemversion "latest"

        defines "OGL_WINDOWS"

    filter "configurations:Debug"
        defines "OGL_DEBUG"
        symbols "On"
        runtime "Debug"

    filter "configurations:Release"
        defines "OGL_RELEASE"
        optimize "On"
        runtime "Release"

    filter "configurations:Dist"
        defines "OGL_DIST"
        optimize "On"
        runtime "Release"