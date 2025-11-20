#pragma once

#include <glad/glad.h>

#include <windows.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <libloaderapi.h>

class Shader {
public:
	/// program ID
	unsigned int ID;

	// Shader(const char* vertexPath, const char* fragmentPath);
	Shader(HGLOBAL vertexShaderHandle, HGLOBAL fragmentShaderHandle);

	void Use();

	void SetBool(const std::string& name, bool value) const;
	void SetInt(const std::string& name, int value) const;
	void SetFloat(const std::string& name, float value) const;

private:
	void CheckCompileErrors(unsigned int shader, std::string type);
};

