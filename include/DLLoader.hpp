/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** DLLoader
*/

#ifndef DLLOADER_HPP_
#define DLLOADER_HPP_
#pragma once
#include <dlfcn.h>
#include <string>
#include <iostream>

template <typename T>
class DLLoader {
    public:
        DLLoader(const std::string &libPath) : handle(nullptr), libPath(libPath), instance(nullptr) {
            handle = dlopen(libPath.c_str(), RTLD_LAZY);
            if (!handle) {
                std::cerr << "Error: " << dlerror() << std::endl;
                throw std::runtime_error("Could not load library: " + libPath);
            }
        }

        ~DLLoader() {
            if (handle) {
                dlclose(handle);
                handle = nullptr;
            }
        }

        T *getInstance(const std::string &entryPoint = "entryPoint") {
            if (instance)
                return instance;
            dlerror();
            entryPoint_t createInstance = reinterpret_cast<entryPoint_t>(dlsym(handle, entryPoint.c_str()));
            const char *error = dlerror();
            if (error) {
                std::cerr << "Error: " << error << std::endl;
                throw std::runtime_error("Could not locate entry point: " + entryPoint);
            }
            instance = createInstance();
            return instance;
            }

        void *getHandle() const {
            return handle;
        }

    private:
        void *handle;
        std::string libPath;
        T *instance;
        using entryPoint_t = T *(*)();
};

#endif /* !DLLOADER_HPP_ */
