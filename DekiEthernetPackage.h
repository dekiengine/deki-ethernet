#pragma once

#ifdef _WIN32
#ifdef DEKI_ETHERNET_EXPORTS
#define DEKI_ETHERNET_API __declspec(dllexport)
#else
#define DEKI_ETHERNET_API __declspec(dllimport)
#endif
#else
#define DEKI_ETHERNET_API __attribute__((visibility("default")))
#endif
