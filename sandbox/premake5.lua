project "Sandbox"
kind "ConsoleApp"
language "C++"
cppdialect "C++23"
externalwarnings("Off")

debugdir "%{wks.location}"

targetdir("%{wks.location}/bin/" .. outputdir .. "/%{prj.name}")
objdir("%{wks.location}/bin-int/" .. outputdir .. "/%{prj.name}")

files {
    "source/**.h",
    "source/**.cpp",
}

links {
    "GameShared",
    "Networking",
    "Engine",
}

includedirs {
    IncludeDirectories["Common"],
    IncludeDirectories["Networking"],
    IncludeDirectories["spdlog"],
    IncludeDirectories["Engine"],
    IncludeDirectories["GLFW"],
    IncludeDirectories["Glad"],
    IncludeDirectories["GLM"],
    IncludeDirectories["GameShared"]
}

filter "configurations:Debug"
defines { "DEBUG" }
symbols "On"
