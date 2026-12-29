#pragma once
#include <Arduino.h>

bool loraInit();
void loraSend(const char* line);