#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "index.h"

namespace py = pybind11;

PYBIND11_MODULE(vector_forge, m) {
    m.doc() = "Fast C++ Vector Index for Python";

    py::class_<VectorIndex>(m, "VectorIndex")
        .def(py::init<>())
        .def("add_vector", &VectorIndex::add_vector)
        .def("search", &VectorIndex::search)
        .def("get_vector", &VectorIndex::get_vector)
        .def("save", &VectorIndex::save)
        .def("load", &VectorIndex::load);
}