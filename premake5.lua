workspace "SorceryMadness"
architecture "x64"
configurations { "Debug", "Release" }
startproject "Client"
outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

warnings "Extra"
--buildoptions { "/WX" }

filter "system:windows"
buildoptions { "/utf-8" }

filter "configurations:Debug"
defines { "DEBUG" }

--Dependencies
include "dependencies"

--Common
include "common"

--Networking
include "networking"

--Game Shared
include "gameShared"

-- Sandbox
include "sandbox"

--Server
include "server"

--Engine
include "engine"

group "Dependencies"
include "vendor/GLFW"
group ""

externalwarnings "Off"
externalincludedirs
{
    IncludeDirectories["spdlog"]
}
