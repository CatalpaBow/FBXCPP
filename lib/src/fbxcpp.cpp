#include <pybind11/pybind11.h>
#include "fbx.h"

namespace py = pybind11;

PYBIND11_MODULE(fbxcpp, m, py::mod_gil_not_used()) {
    m.doc() = "FBX utility bindings";
    m.def(
        "fix_fbx",
        &fbx_utils::fix_fbx,
        py::arg("fbx_path"),
        py::arg("output_path"),
        "Fix FBX textures and export the scene"
    );
}