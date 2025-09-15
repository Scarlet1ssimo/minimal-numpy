// vector_module.c (Corrected Version)

#define PY_SSIZE_T_CLEAN
#include <Python.h>

// Struct definition remains the same
typedef struct {
    PyObject_HEAD
    Py_ssize_t size;
    double *data;
} VectorObject;

static PyTypeObject VectorType; 

// Lifecycle functions remain mostly the same
static void Vector_dealloc(VectorObject *self) {
    PyMem_Free(self->data); 
    Py_TYPE(self)->tp_free((PyObject *) self);
}

static int Vector_init(VectorObject *self, PyObject *args, PyObject *kwds) {
    PyObject *list_obj;

    if (!PyArg_ParseTuple(args, "O!", &PyList_Type, &list_obj)) {
        return -1;
    }

    self->size = PyList_Size(list_obj);
    if (self->size < 0) {
        return -1;
    }

    self->data = PyMem_Malloc(self->size * sizeof(double));
    if (self->data == NULL) {
        PyErr_NoMemory();
        return -1;
    }
    
    for (Py_ssize_t i = 0; i < self->size; i++) {
        PyObject *item = PyList_GetItem(list_obj, i);
        
        // FIX: Use PyNumber_Float to correctly handle both integers and floats.
        PyObject *float_item = PyNumber_Float(item);
        if (float_item == NULL) {
            PyErr_SetString(PyExc_TypeError, "Vector items must be numbers");
            PyMem_Free(self->data);
            self->data = NULL;
            return -1;
        }

        self->data[i] = PyFloat_AsDouble(float_item);
        Py_DECREF(float_item); // We created a new object, so we must decrease its reference count.
    }
    
    return 0;
}

// Vector_add is already correct, but shown for completeness
static PyObject *Vector_add(PyObject *v1, PyObject *v2) {
    if (!PyObject_IsInstance(v1, (PyObject *)&VectorType) || 
        !PyObject_IsInstance(v2, (PyObject *)&VectorType)) {
        PyErr_SetString(PyExc_TypeError, "Both operands must be Vectors");
        return NULL;
    }

    VectorObject *vec1 = (VectorObject *)v1;
    VectorObject *vec2 = (VectorObject *)v2;

    if (vec1->size != vec2->size) {
        PyErr_SetString(PyExc_ValueError, "Vectors must have the same size");
        return NULL;
    }
    
    VectorObject *result = (VectorObject *)VectorType.tp_alloc(&VectorType, 0);
    if (!result) return NULL;
    result->size = vec1->size;
    result->data = PyMem_Malloc(result->size * sizeof(double));
    if (!result->data) {
        Py_DECREF(result);
        PyErr_NoMemory();
        return NULL;
    }
    for (Py_ssize_t i = 0; i < result->size; i++) {
        result->data[i] = vec1->data[i] + vec2->data[i];
    }
    return (PyObject *)result;
}

// FIX: Added the full, proper implementation for subtraction.
static PyObject *Vector_subtract(PyObject *v1, PyObject *v2) {
    // FIX: Added the crucial type checks that were missing before.
    if (!PyObject_IsInstance(v1, (PyObject *)&VectorType) || 
        !PyObject_IsInstance(v2, (PyObject *)&VectorType)) {
        PyErr_SetString(PyExc_TypeError, "Both operands must be Vectors");
        return NULL;
    }

    VectorObject *vec1 = (VectorObject *)v1;
    VectorObject *vec2 = (VectorObject *)v2;

    if (vec1->size != vec2->size) {
        PyErr_SetString(PyExc_ValueError, "Vectors must have the same size");
        return NULL;
    }
    
    VectorObject *result = (VectorObject *)VectorType.tp_alloc(&VectorType, 0);
    if (!result) return NULL;
    result->size = vec1->size;
    result->data = PyMem_Malloc(result->size * sizeof(double));
    if (!result->data) {
        Py_DECREF(result);
        PyErr_NoMemory();
        return NULL;
    }
    for (Py_ssize_t i = 0; i < result->size; i++) {
        result->data[i] = vec1->data[i] - vec2->data[i];
    }
    return (PyObject *)result;
}

// The rest of the file remains the same...

static PyObject *Vector_repr(VectorObject *self) {
    if (self->size == 0) {
        return PyUnicode_FromString("Vector([])");
    }

    // A slightly more useful repr
    PyObject* py_list = PyList_New(self->size);
    for(Py_ssize_t i = 0; i < self->size; ++i) {
        PyList_SET_ITEM(py_list, i, PyFloat_FromDouble(self->data[i]));
    }
    PyObject* list_repr = PyObject_Repr(py_list);
    PyObject* final_repr = PyUnicode_FromFormat("Vector(%U)", list_repr);
    Py_DECREF(py_list);
    Py_DECREF(list_repr);

    return final_repr;
}

static PyNumberMethods Vector_as_number = {
    .nb_add = (binaryfunc)Vector_add,
    .nb_subtract = (binaryfunc)Vector_subtract,
};

static PyTypeObject VectorType = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "minimal_numpy.Vector",
    .tp_doc = "A minimal vector object",
    .tp_basicsize = sizeof(VectorObject),
    .tp_itemsize = 0,
    .tp_flags = Py_TPFLAGS_DEFAULT,
    .tp_new = PyType_GenericNew,
    .tp_init = (initproc)Vector_init,
    .tp_dealloc = (destructor)Vector_dealloc,
    .tp_repr = (reprfunc)Vector_repr,
    .tp_as_number = &Vector_as_number,
};

static PyMethodDef MinimalNumpyMethods[] = {
    {NULL, NULL, 0, NULL}
};

static struct PyModuleDef minimal_numpy_module = {
    PyModuleDef_HEAD_INIT,
    "minimal_numpy",
    "A minimal vector extension module.",
    -1,
    MinimalNumpyMethods
};

PyMODINIT_FUNC PyInit_minimal_numpy(void) {
    PyObject *m;
    if (PyType_Ready(&VectorType) < 0) return NULL;
    m = PyModule_Create(&minimal_numpy_module);
    if (m == NULL) return NULL;
    Py_INCREF(&VectorType);
    if (PyModule_AddObject(m, "Vector", (PyObject *)&VectorType) < 0) {
        Py_DECREF(&VectorType);
        Py_DECREF(m);
        return NULL;
    }
    return m;
}