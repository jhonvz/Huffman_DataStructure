#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>

using namespace std;

struct node {
    char simbolo;
    int frecuencia;
    node* izq, * der;
};

// Función para crear un nuevo nodo del árbol Huffman
node* getNode(char simbolo, int frecuencia, node* izq, node* der) {
    node* nodo = new node();
    nodo->simbolo = simbolo;
    nodo->frecuencia = frecuencia;
    nodo->izq = izq;
    nodo->der = der;
    return nodo;
}

// Comparador para la cola de prioridad
struct comp {
    bool operator()(node* i, node* d) {
        return i->frecuencia > d->frecuencia;
    }
};

// Función para codificar el árbol Huffman y almacenar los códigos en un mapa
void encode(node* raiz, string str, unordered_map<char, string>& codigoHuffman) {
    if (raiz == nullptr)
        return;

    // Se llega a una hoja
    if (!raiz->izq && !raiz->der) {
        codigoHuffman[raiz->simbolo] = str;
    }

    // Recorrer subárbol izquierdo con '0' y derecho con '1'
    encode(raiz->izq, str + "0", codigoHuffman);
    encode(raiz->der, str + "1", codigoHuffman);
}

// Función para decodificar el texto codificado usando el mapa de códigos Huffman
string decode(const unordered_map<string, char>& huffmanCodigo, const string& textoCodificado) {
    string resultado;
    string currentCode;

    // Iterar por cada bit del texto codificado
    for (char bit : textoCodificado) {
        currentCode += bit;

        // Si el código actual se encuentra en el mapa, decodificar
        if (huffmanCodigo.find(currentCode) != huffmanCodigo.end()) {
            resultado += huffmanCodigo.at(currentCode);
            currentCode = "";
        }
    }

    return resultado;
}

// Función principal que crea el árbol Huffman y genera la codificación
void crearArbol(const string& text) {
    unordered_map<char, int> frecuencia;

    // Contar la frecuencia de cada símbolo en el texto
    for (char simbolo : text) {
        frecuencia[simbolo]++;
    }

    // Crear una cola de prioridad para construir el árbol Huffman
    priority_queue<node*, vector<node*>, comp> pq;

    // Insertar todos los caracteres con su frecuencia en la cola
    for (auto pair : frecuencia) {
        pq.push(getNode(pair.first, pair.second, nullptr, nullptr));
    }

    // Construir el árbol Huffman
    while (pq.size() != 1) {
        node* izq = pq.top(); pq.pop();
        node* der = pq.top(); pq.pop();

        int sum = izq->frecuencia + der->frecuencia;
        pq.push(getNode('\0', sum, izq, der));
    }

    node* raiz = pq.top();

    // Crear la tabla de códigos Huffman
    unordered_map<char, string> codigoHuffman;
    encode(raiz, "", codigoHuffman);

    // Mostrar los códigos generados
    cout << "\nLos códigos de Huffman son: \n";
    for (auto pair : codigoHuffman) {
        cout << pair.first << " " << pair.second << '\n';
    }

    // Codificar el texto usando los códigos de Huffman
    cout << "\nEl mensaje original era: " << text << '\n';
    string textoCodificado;
    for (char simbolo : text) {
        textoCodificado += codigoHuffman[simbolo];
    }

    cout << "\nEl texto codificado es: \n" << textoCodificado << '\n';

    // Mapa inverso para decodificar (de código a símbolo)
    unordered_map<string, char> huffmanCodigoInverso;
    for (auto pair : codigoHuffman) {
        huffmanCodigoInverso[pair.second] = pair.first;
    }

    // Decodificar el texto codificado
    string textoDecodificado = decode(huffmanCodigoInverso, textoCodificado);
    cout << "\nEl texto decodificado es: \n" << textoDecodificado << '\n';
}

int main() {
    string text = "elarbolhuffman";
    crearArbol(text);
    return 0;
}