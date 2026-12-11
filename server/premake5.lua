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
    "%{wks.location}/Common/source",
    "%{wks.location}/Networking/source",
    "%{wks.location}/vendor/spdlog/include",
    IncludeDirectories["GameShared"]
}

filter "configurations:Debug"
symbols "On"

filter "configurations:Release"
optimize "On"
