#include <iostream>
#include <string> 
using namespace std;


class Item
{
private:
    string nombre;
    int precio;

public:
    
    Item() : nombre(""), precio(0) {}

    
    Item(string nombre, int precio) 
    {
        this->nombre = nombre;
        this->precio = precio;
    }

    // Getters
    string getNombre() const
    {
        return nombre;
    }

    int getPrecio() const
    {
        return precio;
    }

    // Muestra la info
    void info() const
    {
        cout << "Nombre " << nombre << endl;
        cout << "Precio " << precio << endl;
    }

    // Sobrecarga de operadores para usar en ordenamientos
     bool operator>(const Item &other) const
    {
        return this->precio > other.precio;
    }

    bool operator<(const Item &other) const
    {
        return this->precio < other.precio;
    }

    bool operator<=(const Item &other) const
    {
        return this->precio <= other.precio;
    }

    bool operator>=(const Item &other) const
    {
        return this->precio >= other.precio;
    }
};



// Bubble Sort
void bubbleSort(Item *A, int n, bool asc = true)
{
    for (int i = 0; i < n - 1; i++)
    {
        bool change = false;

        for (int j = 0; j < n - i - 1; j++)
            {

                if(asc) //para que cheque si es ascendente y si no pos que cambie
                {
                    if (A[j] > A[j + 1])
                        {
                            Item aux = A[j];
                            A[j] = A[j + 1];
                            A[j + 1] = aux;
                            change = true;
                        }
                }
                else
                {

                    if (A[j] < A[j + 1])
                        {
                            Item aux = A[j];
                            A[j] = A[j + 1];
                            A[j + 1] = aux;
                            change = true;
                        }
                }
            }
        if (!change)
            break;
    }
}

// Swap Sort
void swapSort(Item *A, int n, bool asc = true)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if(asc)
            {
                if (A[i] > A[j])
                {
                    Item aux = A[i];
                    A[i] = A[j];
                    A[j] = aux;
                }
            }
            else
            {
                 if (A[i] < A[j])
                {
                    Item aux = A[i];
                    A[i] = A[j];
                    A[j] = aux;
                }
            }
        }
    }
}

// Selection Sort
void selectionSort(Item *A, int n, bool asc = true)
{
    for (int i = 0; i < n - 1; i++)
    {
        int indexMin = i;
        for (int j = i + 1; j < n; j++)
        {
            if (asc)  
            {
                if (A[j] < A[indexMin])
                    indexMin = j;
            }
            else      
            {
                if (A[j] > A[indexMin])
                    indexMin = j;
            }
        }

        
        if (indexMin != i)
        {
            Item aux = A[indexMin];
            A[indexMin] = A[i];
            A[i] = aux;
        }
    }
}


// Insertion Sort (template, se puede usar comp Item)
template <class T>
void insertionSort(T *A, int n, bool asc = true)
{
    for (int i = 1; i < n; i++)
    {
        T c = A[i];
        int j = i - 1;

        if (asc) // ascendente
        {
            while (j >= 0 && A[j] > c)
            {
                A[j + 1] = A[j];
                j--;
            }
        }
        else // descendente
        {
            while (j >= 0 && A[j] < c)
            {
                A[j + 1] = A[j];
                j--;
            }
        }

        A[j + 1] = c;
    }
}


void merge(Item *A, int l, int m, int r, bool asc = true)
{
    int s1 = m - l + 1;
    int s2 = r - m;

    Item *L = new Item[s1];
    Item *R = new Item[s2];

    for (int i = 0; i < s1; i++)   
        L[i] = A[l + i];
    for (int j = 0; j < s2; j++)   
        R[j] = A[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < s1 && j < s2)
    {
        if (asc) // ascendente
        {
            if (L[i] <= R[j])
            {
                A[k] = L[i];
                i++;
            }
            else
            {
                A[k] = R[j];
                j++;
            }
        }
        else // descendente
        {
            if (L[i] >= R[j])
            {
                A[k] = L[i];
                i++;
            }
            else
            {
                A[k] = R[j];
                j++;
            }
        }
        k++;
    }

    while (i < s1) { A[k] = L[i]; i++; k++; }
    while (j < s2) { A[k] = R[j]; j++; k++; }

    delete[] L;
    delete[] R;
}

void mergeSort(Item *A, int l, int r, bool asc = true)
{
    if (l < r)
    {
        int m = l + (r - l) / 2;
        mergeSort(A, l, m, asc);
        mergeSort(A, m + 1, r, asc);
        merge(A, l, m, r, asc);
    }
}



template <class T> // parte del quick sort
int partition(T *A, int l, int r, bool asc = true)
{
    T pivot = A[r];     
    int i = l - 1;      

    for (int j = l; j <= r - 1; j++)
    {
        if (asc)  // orden ascendente
        {
            if (A[j] < pivot)
            {
                i++;
                T aux = A[i];
                A[i] = A[j];
                A[j] = aux;
            }
        }
        else      // orden descendente
        {
            if (A[j] > pivot)
            {
                i++;
                T aux = A[i];
                A[i] = A[j];
                A[j] = aux;
            }
        }
    }

    T aux = A[i + 1];
    A[i + 1] = A[r];
    A[r] = aux;

    return i + 1;
}


template <class T>
void quickSort(T *A, int l, int r, bool asc = true)
{
    if (l < r)
    {
        int pivot = partition(A, l, r, asc);
        quickSort(A, l, pivot - 1, asc);
        quickSort(A, pivot + 1, r, asc);
    }
}






int main()
{
    Item item1("Sword", 50);
    Item item2("Leather Armor", 75);
    Item item3("Health Potion", 10);
    Item item4("Mana Potion", 12);
    Item item5("Steel Shield", 60);
    Item item6("Bow and 20 Arrows", 40);
    Item item7("Magic Ring", 120);
    Item item8("Fire Spell Scroll", 30);
    Item item9("Traveler´s Boots", 25);
    Item item10("Amulet of Protection", 200);

    Item tienda[10] = {item1, item2, item3, item4, item5, item6, item7, item8, item9, item10};

    cout << "\nLista no ordenada:\n";
    for (int i = 0; i < 10; i++)
        tienda[i].info();


    
    /*
    // Bubble sort ascendente
    bubbleSort(tienda, 10,true);
    cout << "\nLista ordenada por precio usando bubble sort (menor a mayor):\n";
    for (int i = 0; i < 10; i++) {
        tienda[i].info();
    }
    
    // Bubble sort descendente 
    bubbleSort(tienda, 10,false);
    cout << "\nLista ordenada por precio usando bubble sort (mayor a menor):\n";
    for (int i = 0; i < 10; i++) {
        tienda[i].info();
    }
    */


    

    /*
    //swap sort ejemplo ascendente
    swapSort(tienda, 10, true );
    cout << "\nLista ordenada por precio usadno Swap sort (menor a mayor):\n";
    for (int i = 0; i < 10; i++) {
        tienda[i].info();
     }

    //swap sort ejemplo descendente
    swapSort(tienda, 10, false );
    cout << "\nLista ordenada por precio usadno Swap sort (mayor a menor):\n";
    for (int i = 0; i < 10; i++) {
        tienda[i].info();
    }
    */
    

    
        
    /*
    //Selection sort  ascendente
    selectionSort(tienda, 10,true);
    cout << "\nLista ordenada por precio usadno Selection sort (menor a mayor):\n";
    for (int i = 0; i < 10; i++) {
        tienda[i].info();
    }
    //Selection sort  ascendente
    selectionSort(tienda, 10, false);
    cout << "\nLista ordenada por precio usadno Selection sort (mayor a menor):\n";
    for (int i = 0; i < 10; i++) {
        tienda[i].info();
    }
    */
    
    
    
    /*
    //Insertion sort ascendente
    insertionSort(tienda, 10,true);
    cout << "\nLista ordenada por precio usadno Insertion sort (menor a mayor):\n";
    for (int i = 0; i < 10; i++) {
        tienda[i].info();
    }
     //Insertion sort ascendente
    insertionSort(tienda, 10,false);
    cout << "\nLista ordenada por precio usadno Insertion sort (mayor a menor):\n";
    for (int i = 0; i < 10; i++) {
        tienda[i].info();
    }
    */
    

    /*
    // Merge sort  ascendente
    mergeSort(tienda, 0, 9, true); // asc = true
    cout << "\nLista ordenada por precio usando Merge sort (menor a mayor):\n";
    for (int i = 0; i < 10; i++)
        tienda[i].info();

    // Merge sort descendente
    mergeSort(tienda, 0, 9, false); // asc = false
    cout << "\nLista ordenada por precio usando Merge sort (mayor a menor):\n";
    for (int i = 0; i < 10; i++)
        tienda[i].info();

    */
    

    
        // Quick sort ascendente
    quickSort(tienda, 0, 9, true);
    cout << "\nLista ordenada por precio usando Quick sort (menor a mayor):\n";
    for (int i = 0; i < 10; i++)
        tienda[i].info();

    // Quick sort descendente
    quickSort(tienda, 0, 9, false);
    cout << "\nLista ordenada por precio usando Quick sort (mayor a menor):\n";
    for (int i = 0; i < 10; i++)
        tienda[i].info();
    



    return 0;
}
