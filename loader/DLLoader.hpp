/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** DLLoader
*/

#ifndef DLLOADER_HPP_
#define DLLOADER_HPP_

#include <dlfcn.h>
#include <iostream>
#include <memory>
#include <string>

template <typename T>
class DLLoader {
public:
    DLLoader(std::string const &path);
    ~DLLoader();
    T *getInstance(std::string const &symbol = "myEntryPoint");
    bool hasSymbol(std::string const &symbol);

protected:
private:
    std::string _path;
    void *_handle;
    using InstanceFunc = T *(*)();
};

class DLLoaderException : public std::runtime_error {
public:
    explicit DLLoaderException(const std::string &message) : std::runtime_error(message) {}
};

static void closeLibrary(void *handle) {
    if (handle) {
        dlclose(handle);
    }
}

static void *loadLibrary(const std::string &path) {
    void *handle = dlopen(path.c_str(), RTLD_LAZY);
    const char *error = dlerror();
    if (error != nullptr) {
        std::cerr << "Error loading library: " << error << std::endl;
    }
    if (!handle) {
        throw DLLoaderException("Error loading library: " + std::string(error));
    }
    return handle;
}

template <typename T>
DLLoader<T>::DLLoader(std::string const &path) {
    _path = path;
    _handle = loadLibrary(_path);
}

template <typename T>
DLLoader<T>::~DLLoader() {
    closeLibrary(_handle);
}

template <typename T>
T *DLLoader<T>::getInstance(std::string const &symbol) {
    if (!_handle) {
        throw DLLoaderException("Library not loaded.");
    }
    dlerror();
    auto funcPtr = reinterpret_cast<InstanceFunc>(dlsym(_handle, symbol.c_str()));
    const char *error = dlerror();
    if (error != nullptr) {
        throw DLLoaderException("Error finding symbol: " + std::string(error));
    }
    T *instance = funcPtr();
    if (!instance)
        throw DLLoaderException("Error creating instance from symbol.");
    return instance;
}

template <typename T>
inline bool DLLoader<T>::hasSymbol(std::string const &symbol) {
    if (!_handle) {
        throw DLLoaderException("Library not loaded.");
    }
    dlerror();
    (void)dlsym(_handle, symbol.c_str());
    const char *error = dlerror();
    return error == nullptr;
}

#endif /* !DLLOADER_HPP_ */
