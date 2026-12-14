#pragma once

#include <Common/Logger/Logger.h>

// Log messages of the Engine project.
// Format: "What happened | Key: {0} | Key: {1}". Errors and warnings start with [Class::Method].
// LOG_DEBUG is used where a failure is only passed up and the caller logs it with more context.

// Application and window
#define ENGINE_LOG_APPLICATION_INIT_FAILED			LOG_WITH_FUNCTION("Failed to initialize the application")
#define ENGINE_LOG_WINDOW_INIT_FAILED				LOG_WITH_FUNCTION("Failed to initialize the window | Title: {0} | Size: {1}x{2}")
#define ENGINE_LOG_RENDERER_INIT_FAILED				LOG_WITH_FUNCTION("Failed to initialize the 2D renderer")
#define ENGINE_LOG_GLFW_INIT_FAILED					LOG_WITH_FUNCTION("Failed to initialize GLFW | Error: {0} | Reason: {1}")
#define ENGINE_LOG_WINDOW_CREATE_FAILED				LOG_WITH_FUNCTION("Failed to create the GLFW window | Title: {0} | Size: {1}x{2} | Error: {3} | Reason: {4}")
#define ENGINE_LOG_WINDOW_CREATED					"Window created | Title: {0} | Size: {1}x{2}"

// OpenGL
#define ENGINE_LOG_GLAD_INIT_FAILED					LOG_WITH_FUNCTION("Failed to load the OpenGL functions (glad)")
#define ENGINE_LOG_OPENGL_VENDOR					"OpenGL vendor: {0}"
#define ENGINE_LOG_OPENGL_RENDERER					"OpenGL renderer: {0}"
#define ENGINE_LOG_OPENGL_VERSION					"OpenGL version: {0}"
#define ENGINE_LOG_OPENGL_GLSL_VERSION				"GLSL version: {0}"
#define ENGINE_LOG_UNSUPPORTED_OPENGL_VERSION		LOG_WITH_FUNCTION("OpenGL version: {0} is not supported.")

// Files
#define ENGINE_LOG_FILE_OPEN_FAILED					LOG_WITH_FUNCTION("Failed to open file | Path: {0}")
#define ENGINE_LOG_FILE_EMPTY						LOG_WITH_FUNCTION("File is empty or unreadable | Path: {0}")

// Shaders
#define ENGINE_LOG_SHADER_CREATED					"Shader created | Name: {0} | Time: {1} ms"
#define ENGINE_LOG_SHADER_CREATE_FAILED				LOG_WITH_FUNCTION("Failed to create shader | Name: {0}")
#define ENGINE_LOG_SHADER_COMPILE_FAILED			LOG_WITH_FUNCTION("Failed to compile shader | Name: {0} | Stage: {1}\n{2}")
#define ENGINE_LOG_SHADER_LINK_FAILED				LOG_WITH_FUNCTION("Failed to link shader | Name: {0}\n{1}")

// Resources
#define ENGINE_LOG_RESOURCE_ALREADY_LOADED			LOG_WITH_FUNCTION("Resource is already loaded | Kind: {0} | Name: {1}")
#define ENGINE_LOG_TEXTURE_LOAD_FAILED				LOG_WITH_FUNCTION("Failed to load texture | Name: {0} | Path: {1} | Reason: {2}")
#define ENGINE_LOG_MATERIAL_SHADER_MISSING			LOG_WITH_FUNCTION("Cannot create material: shader is missing or invalid | Material: {0} | Shader: {1}")
#define ENGINE_LOG_MATERIAL_TEXTURE_MISSING			LOG_WITH_FUNCTION("Cannot create material: texture is missing | Material: {0} | Texture: {1}")

// Rendering
#define ENGINE_LOG_MATERIAL_NO_SHADER				LOG_WITH_FUNCTION("Material has no shader program")
#define ENGINE_LOG_MATERIAL_NO_TEXTURE				LOG_WITH_FUNCTION("Material has no texture")
#define ENGINE_LOG_RENDER_COMMAND_NO_MATERIAL		LOG_WITH_FUNCTION("Render command skipped: no material")

// Layers and game objects
#define ENGINE_LOG_LAYER_INIT_FAILED				LOG_WITH_FUNCTION("Failed to initialize layer | Layer: {0}")
#define ENGINE_LOG_LAYER_ATTACH_FAILED				LOG_WITH_FUNCTION("Failed to attach layer | Layer: {0}")
#define ENGINE_LOG_LAYER_LOAD_CONTENT_FAILED		LOG_WITH_FUNCTION("Failed to load layer content | Layer: {0}")
#define ENGINE_LOG_GAME_OBJECT_INIT_FAILED			LOG_WITH_FUNCTION("Failed to initialize game object | Type: {0}")
