#pragma once

#include "artcode.hpp"
#include <array>
#include <cstdio>
#include <glm/glm.hpp>
#include <stdexcept>
// NOTE:for now this projects only works for windows and linux
#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#endif

struct DistortPos {
    Vec2 pos;
    int  index;

    DistortPos()
        : pos(0.0f),
          index(-1),
          _padding(0) {}
    DistortPos(Vec2 _pos, int _index)
        : pos(_pos),
          index(_index),
          _padding(0) {}

  private:
    int _padding;
};

struct PHandle {
    Vec2 position;
    int  id;

    PHandle()
        : position(0.0f),
          id(0),
          _padding(0) {}

  private:
    int _padding;
};

struct PenInstance {
    size_t                   size;
    std::array<PHandle, 500> items;
};

struct DistortData {
    size_t                    size = 0;
    std::array<DistortPos, 8> items;
};

struct PushConstants {
    Vec4  bg_color   = Vec4{1.0f};
    Vec4  color      = Vec4{1.0f};
    Vec2  pos        = Vec2{0.0f};
    Vec2  shape_data = Vec2{0.0f};
    Vec2  mesh_size  = Vec2{1.0f};
    Vec2  p0         = Vec2{0.0f};
    Vec2  p1         = Vec2{1.0f};
    Vec2  p2         = Vec2{1.0f};
    float stroke     = 10.0f;
    float rotate     = 0.0f;
    int   fill       = 0;
    int   distort    = 0;
    int   shape_type = 0;
};

namespace Shared {
    struct Instance {
        PushConstants constants;
        DistortData   distort_data;
        PenInstance   pen_data;
    };

    struct Region {
        size_t                            size = 0;
        std::array<Shared::Instance, 500> instance;
    };

#ifdef _WIN32
    inline static HANDLE hmap_file = nullptr;
    inline static void*  ptr       = nullptr;
#endif

    struct Memory {
        static inline Shared::Region* region;

        // TODO:add exceptions
        static void load_shared_memory() {
            bool       first_init  = false;
            const auto region_size = sizeof(Shared::Region);
#ifdef _WIN32
            // open shared memory first
            hmap_file =
                OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, "Local\\artcode_instances");

            if (hmap_file == NULL) {
                // create if not exist yet
                hmap_file =
                    CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                                       region_size, "Local\\artcode_instances");

                if (hmap_file != NULL) {
                    ptr = MapViewOfFile(hmap_file, FILE_MAP_ALL_ACCESS, 0, 0, region_size);

                    if (ptr == NULL) {
                        CloseHandle(hmap_file);
                        throw std::runtime_error(
                            "Failed to create and read shared memory!");
                    }
                } else {
                    throw std::runtime_error("Failed to create shared memory!");
                }
                // set region
                region = static_cast<Shared::Region*>(ptr);

                first_init = true;
            } else {
                ptr = MapViewOfFile(hmap_file, FILE_MAP_ALL_ACCESS, 0, 0, region_size);

                if (ptr == NULL) {
                    CloseHandle(hmap_file);
                    throw std::runtime_error("Failed to read shared memory!");
                }
                // set region
                region = static_cast<Shared::Region*>(ptr);
            }
#else
            // uses POSIX functions, returns -1 cuz of O_EXCL if process exists
            int fd     = shm_open("/artcode_instances", O_CREAT | O_EXCL | O_RDWR, 0666);
            first_init = fd != -1;
            // immidiate close if fd already exist
            if (!first_init) {
                fd = shm_open("/artcode_instances", O_RDWR, 0666);
            } else {
                // TODO:add proper error handling
                const auto result = ftruncate(fd, region_size);
                if (result == -1) {
                    assert("truncate failed!");
                    return;
                }
            }
            region = (Shared::Region*)mmap(nullptr, region_size, PROT_READ | PROT_WRITE,
                                           MAP_SHARED, fd, 0);

            close(fd);
#endif
            if (first_init)
                Shared::Memory::reset_instance();
        }

        // TODO:currently this function only runs if the program "safely" exits, this
        // means if program crashes, undefined behaviour causing a crash this function
        // doesnt get executed, find a way to execute this no matter what happen!
        static void cleanup() {
#ifdef _WIN32
            UnmapViewOfFile(ptr);
            CloseHandle(hmap_file);
#else
            munmap(region, sizeof(Shared::Region));
            shm_unlink("/artcode_instances");
#endif
        }

        static void register_constants(const PushConstants& push_const) {
            check_instance_size();

            auto& inst = region->instance[region->size];

            inst.constants = push_const;
        }

        static void register_distort_data(const std::array<DistortPos, 8> distort_data,
                                          size_t                          size) {
            check_instance_size();

            auto& inst = region->instance[region->size];
            // set size to not be 0
            size = size == 0 ? 1 : size;

            inst.distort_data.size  = size;
            inst.distort_data.items = distort_data;
        }

        static void register_pen_data(const std::array<PHandle, 500>& pen_handles,
                                      size_t                          size) {
            check_instance_size();

            auto& inst = region->instance[region->size];
            // set size to not be 0
            size = size == 0 ? 1 : size;

            inst.pen_data.size  = size;
            inst.pen_data.items = pen_handles;
        }

        static void increment_instance_size() { region->size++; }

        // TODO:add proper error handling
        static void check_instance_size() {
            if (!region || region->size > 500) {
                throw std::runtime_error(
                    "Max instances reached! or something wrong with instance creation!");
                return;
            }
        }

        static size_t get_intance_size() { return region->size; }

        static Shared::Instance get_instance(size_t idx) { return region->instance[idx]; }

        static PushConstants get_constants(size_t idx) {
            return region->instance[idx].constants;
        }

        static DistortData get_distort_data(size_t idx) {
            return region->instance[idx].distort_data;
        }

        static void reset_instance() {
            region->size = 0;
            std::fill(region->instance.begin(), region->instance.end(), Shared::Instance{});
        }
    };
} // namespace Shared
