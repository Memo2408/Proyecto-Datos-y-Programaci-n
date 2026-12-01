#ifndef MIN_HEAP_HPP
#define MIN_HEAP_HPP

#include <vector>
#include <stdexcept>
#include <functional>

using namespace std;

// Monticulo binario generico usado como cola de prioridad (Min-Heap por defecto).
// T: tipo de dato almacenado, Comparador: devuelve true si el primer elemento tiene mayor prioridad.
template <typename T, typename Comparador = less<T>>
class MinHeap {
private:
    vector<T> datos;
    Comparador comp;

    // Sube un elemento hasta recuperar la propiedad del monticulo.
    void siftUp(size_t indice) {
        while (indice > 0) {
            size_t padre = (indice - 1) / 2;
            if (comp(datos[indice], datos[padre])) {
                swap(datos[indice], datos[padre]);
                indice = padre;
            } else {
                break;
            }
        }
    }

    // Baja un elemento comparandolo con sus hijos para mantener el orden.
    void siftDown(size_t indice) {
        size_t n = datos.size();
        while (true) {
            size_t izq = 2 * indice + 1;
            size_t der = 2 * indice + 2;
            size_t mejor = indice;

            if (izq < n && comp(datos[izq], datos[mejor])) {
                mejor = izq;
            }
            if (der < n && comp(datos[der], datos[mejor])) {
                mejor = der;
            }
            if (mejor == indice) {
                break;
            }
            swap(datos[indice], datos[mejor]);
            indice = mejor;
        }
    }

public:
    // Crea un monticulo vacio con el comparador por defecto.
    MinHeap() = default;

    // Crea un monticulo vacio con un comparador propio (por ejemplo, para ordenar de mayor a menor).
    explicit MinHeap(const Comparador& c) : comp(c) {}

    // Indica si el monticulo no tiene elementos.
    bool empty() const { return datos.empty(); }

    // Regresa cuantos elementos hay en el monticulo.
    size_t size() const { return datos.size(); }

    // Elimina todos los elementos.
    void clear() { datos.clear(); }

    // Inserta un nuevo elemento y lo reubica.
    void push(const T& valor) {
        datos.push_back(valor);
        siftUp(datos.size() - 1);
    }

    // Devuelve el elemento con mayor prioridad sin quitarlo.
    const T& top() const {
        if (datos.empty()) {
            throw runtime_error("El monticulo esta vacio");
        }
        return datos[0];
    }

    // Extrae la raiz del monticulo y reajusta el resto.
    T pop() {
        if (datos.empty()) {
            throw runtime_error("El monticulo esta vacio");
        }
        T raiz = datos[0];
        datos[0] = datos.back();
        datos.pop_back();
        if (!datos.empty()) {
            siftDown(0);
        }
        return raiz;
    }
};

// Funcion auxiliar para HeapSort sobre un vector usando un comparador dado.
template <typename T, typename Comparador = less<T>>
void heapSort(vector<T>& lista, Comparador comp = Comparador()) {
    MinHeap<T, Comparador> monticulo(comp);
    for (const auto& item : lista) {
        monticulo.push(item);
    }
    for (size_t i = 0; i < lista.size(); ++i) {
        lista[i] = monticulo.pop();
    }
}

#endif
