workspace "SorceryMadness"
architecture "x64"
configurations { "Debug", "Release" }
startproject "Client"
outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

filter "system:windows"
buildoptions { "/utf-8" }

filter "configurations:Debug"
defines { "DEBUG" }

--Dependencies
include "dependencies"

--Common
include "source/common"

--Networking
include "source/networking"

--Game Shared
include "source/gameShared"

-- Sandbox
include "source/sandbox"

--Server
include "source/server"

--Engine
include "source/engine"

group "Dependencies"
include "source/vendor/GLFW"
group ""
