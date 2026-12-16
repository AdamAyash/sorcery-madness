project "Server"
kind "ConsoleApp"
language "C++"
cppdialect "C++23"
externalwarnings("Off")

targetdir("%{wks.location}/bin/" .. outputdir .. "/%{prj.name}")
objdir("%{wks.location}/bin-int/" .. outputdir .. "/%{prj.name}")

files {
    "source/**.h",
    "source/**.cpp",
}

links {
    "Networking",
    "GameShared"
}

includedirs {
    IncludeDirectories["Common"],
    IncludeDirectories["Networking"],
    IncludeDirectories["spdlog"],
    IncludeDirectories["GameShared"]
}

filter "configurations:Debug"
symbols "On"

filter "configurations:Release"
optimize "On"
