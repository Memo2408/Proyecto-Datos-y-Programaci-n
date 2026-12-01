#ifndef TABLA_HASH_HPP
#define TABLA_HASH_HPP

#include <vector>
#include <list>
#include <string>
#include <cstdint>
#include <functional>

using namespace std;

// Tabla de dispersion generica con manejo de colisiones por direccionamiento enlazado.
template <typename Clave, typename Valor>
class TablaHash {
private:
    // Pareja clave-valor que se guarda dentro de cada cubeta.
    struct Par {
        Clave clave;
        Valor valor;
    };

    vector<list<Par>> cubetas;
    size_t cantidadElementos;

    // Calcula el indice de la cubeta aplicando aritmetica modular.
    size_t obtenerIndice(const Clave& clave, size_t totalCubetas) const {
        return hash<Clave>{}(clave) % totalCubetas;
    }

    // Duplica el numero de cubetas cuando el factor de carga supera 0.75.
    void rehash() {
        size_t nuevoTam = cubetas.size() * 2 + 1;
        vector<list<Par>> nuevasCubetas(nuevoTam);

        for (const auto& lista : cubetas) {
            for (const auto& par : lista) {
                size_t idx = obtenerIndice(par.clave, nuevoTam);
                nuevasCubetas[idx].push_back(par);
            }
        }
        cubetas = move(nuevasCubetas);
    }

public:
    // Crea la tabla con el numero de cubetas indicado (de preferencia un numero primo).
    explicit TablaHash(size_t capacidadInicial = 101)
        : cubetas(capacidadInicial), cantidadElementos(0) {}

    // Regresa cuantas claves hay guardadas.
    size_t size() const { return cantidadElementos; }

    // Indica si la tabla no tiene claves.
    bool empty() const { return cantidadElementos == 0; }

    // Vacia todas las cubetas sin cambiar su numero.
    void clear() {
        for (auto& lista : cubetas) {
            lista.clear();
        }
        cantidadElementos = 0;
    }

    // Inserta o actualiza el valor asociado a una clave.
    void insertar(const Clave& clave, const Valor& valor) {
        if (static_cast<double>(cantidadElementos + 1) / cubetas.size() > 0.75) {
            rehash();
        }
        size_t idx = obtenerIndice(clave, cubetas.size());
        for (auto& par : cubetas[idx]) {
            if (par.clave == clave) {
                par.valor = valor;
                return;
            }
        }
        cubetas[idx].push_back({clave, valor});
        ++cantidadElementos;
    }

    // Verifica si la clave existe en la tabla.
    bool contiene(const Clave& clave) const {
        size_t idx = obtenerIndice(clave, cubetas.size());
        for (const auto& par : cubetas[idx]) {
            if (par.clave == clave) {
                return true;
            }
        }
        return false;
    }

    // Busca una clave y devuelve un puntero al valor si existe, o nullptr si no.
    Valor* buscar(const Clave& clave) {
        size_t idx = obtenerIndice(clave, cubetas.size());
        for (auto& par : cubetas[idx]) {
            if (par.clave == clave) {
                return &par.valor;
            }
        }
        return nullptr;
    }

    // Igual que buscar, pero para tablas constantes (el valor no se puede modificar).
    const Valor* buscar(const Clave& clave) const {
        size_t idx = obtenerIndice(clave, cubetas.size());
        for (const auto& par : cubetas[idx]) {
            if (par.clave == clave) {
                return &par.valor;
            }
        }
        return nullptr;
    }

    // Devuelve todos los valores almacenados (util para reportes).
    vector<Valor> obtenerValores() const {
        vector<Valor> resultado;
        resultado.reserve(cantidadElementos);
        for (const auto& lista : cubetas) {
            for (const auto& par : lista) {
                resultado.push_back(par.valor);
            }
        }
        return resultado;
    }
};

#endif
