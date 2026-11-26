#pragma once

#include <stddef.h>

#ifndef NULL
#define NULL 0
#endif
#ifndef _Nullable
#define _Nullable
#endif

#define def_delegate(name, returns, ...) typedef returns (*name)(__VA_ARGS__)
#define ExportOtherFile(filePath)
#define suppressGC
#define dotnet_ignore

#ifdef __cplusplus

#define defaultof(type) type{}
#define exportC extern "C"

#else

#define defaultof(type) (type){}
#define exportC

#endif

#define BeginExports()
#define EndExports()

#ifndef DynamicFunction

#ifdef WINDOWS
#define exportDynamic __declspec(dllexport)
#define importDynamic __declspec(dllimport)
#else
#define exportDynamic __attribute__((visibility("default")))
#define importDynamic
#endif

#ifdef EXPORT_DYNAMIC_LIBRARY
#define DynamicFunction exportDynamic
#else
#define DynamicFunction importDynamic
#endif

#endif

typedef void (*AnyFunctionPointer)();