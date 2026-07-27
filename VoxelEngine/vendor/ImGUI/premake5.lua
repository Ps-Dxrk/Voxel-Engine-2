project "ImGui"
    location "VoxelEngine"
    kind "StaticLib"
    language "C++"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    files {
        "src/**.h",
        "src/**.cpp"
    }

    filter "system:windows"
        systemversion "latest"
        staticruntime "On"

        filter { "system:windows", "configurations:Release" }
            buildoptions "/MT"

        filter { "system:windows", "configurations:Debug" }
            buildoptions "/MTd"

        filter { "system:windows", "configurations:Dist" }
            buildoptions "/MT"