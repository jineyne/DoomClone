#pragma once

class DLog
{
public:
    static void Initialize();
    static void Shutdown();

public:
    static void Info(const char *Message);
};

#define LOG_INFO(Message) DLog::Info(Message)

