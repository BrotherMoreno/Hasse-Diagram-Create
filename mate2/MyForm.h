#pragma once
#include <vector>
#include <string>
#include <msclr/marshal_cppstd.h>
#include <algorithm>
using namespace std;

namespace HasseApp {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Collections::Generic;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    // Utilidad para convertir String^ a int
    int toInt(String^ s) {
        int v = 0;
        Int32::TryParse(s, v);
        return v;
    }

    // Clase para relaciones
    class Relacion {
    public:
        vector<pair<int, int>> pares;
        int n;
        vector<int> elementos;

        Relacion(const vector<pair<int, int>>& p, const vector<int>& elems)
            : pares(p), elementos(elems), n((int)elems.size()) {
        }

        // Matriz de adyacencia
        vector<vector<int>> matriz() const {
            vector<vector<int>> m(n, vector<int>(n, 0));
            for (auto& par : pares) {
                int i = find(elementos.begin(), elementos.end(), par.first) - elementos.begin();
                int j = find(elementos.begin(), elementos.end(), par.second) - elementos.begin();
                if (i < n && j < n) m[i][j] = 1;
            }
            return m;
        }

        // Reflexiva
        bool esReflexiva() const {
            for (int i = 0; i < n; ++i) {
                if (find(pares.begin(), pares.end(), make_pair(elementos[i], elementos[i])) == pares.end())
                    return false;
            }
            return true;
        }

        // Antisimétrica
        bool esAntisimetrica() const {
            for (auto& par : pares) {
                if (par.first != par.second) {
                    if (find(pares.begin(), pares.end(), make_pair(par.second, par.first)) != pares.end())
                        return false;
                }
            }
            return true;
        }

        // Transitiva
        bool esTransitiva() const {
            for (auto& a : pares) {
                for (auto& b : pares) {
                    if (a.second == b.first) {
                        if (find(pares.begin(), pares.end(), make_pair(a.first, b.second)) == pares.end())
                            return false;
                    }
                }
            }
            return true;
        }

        // Elimina reflexivos y transitivos para Hasse
        vector<vector<int>> matrizHasse() const {
            vector<vector<int>> m = matriz();
            // Eliminar reflexivos
            for (int i = 0; i < n; ++i) m[i][i] = 0;
            // Eliminar transitivos
            for (int k = 0; k < n; ++k)
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        if (m[i][k] && m[k][j]) m[i][j] = 0;
            return m;
        }
    };

    public ref class MainForm : public Form
    {
    private:
        // Sección de ingreso de número y divisores
        Label^ lblNum;
        TextBox^ txtNum;
        Button^ btnDivisores;
        Label^ lblDivisores;
        ListBox^ lstDivisores;

        // Sección de pares ordenados
        Label^ lblEjemplo;
        Label^ lblA;
        Label^ lblB;
        TextBox^ txtA;
        TextBox^ txtB;
        Button^ btnIngresarPar;
        ListBox^ lstPares;

        // Subconjuntos y relación
        Label^ lblSubconjuntoD;
        TextBox^ txtSubconjuntoD;
        Label^ lblSubconjuntoUsuario;
        TextBox^ txtSubconjuntoUsuario;
        Button^ btnClear;
        Button^ btnCalcular;

        // Propiedades
        Label^ lblReflexiva;
        TextBox^ txtReflexiva;
        Label^ lblAntisimetrica;
        TextBox^ txtAntisimetrica;
        Label^ lblTransitiva;
        TextBox^ txtTransitiva;

        // Diagrama de Hasse
        Label^ lblHasse;
        TextBox^ txtConexiones;
        Button^ btnHasse;
        PictureBox^ canvas;

        // Datos internos
        List<int>^ elementos;
        List<Tuple<int, int>^>^ pares;

    public:
        MainForm(void)
        {
            elementos = gcnew List<int>();
            pares = gcnew List<Tuple<int, int>^>();
            InitializeComponent();
        }

    protected:
        ~MainForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void)
        {
            // Ingreso de número y divisores
            this->lblNum = gcnew Label();
            this->txtNum = gcnew TextBox();
            this->btnDivisores = gcnew Button();
            this->lblDivisores = gcnew Label();
            this->lstDivisores = gcnew ListBox();

            // Pares ordenados
            this->lblEjemplo = gcnew Label();
            this->lblA = gcnew Label();
            this->lblB = gcnew Label();
            this->txtA = gcnew TextBox();
            this->txtB = gcnew TextBox();
            this->btnIngresarPar = gcnew Button();
            this->lstPares = gcnew ListBox();

            // Subconjuntos y relación
            this->lblSubconjuntoD = gcnew Label();
            this->txtSubconjuntoD = gcnew TextBox();
            this->lblSubconjuntoUsuario = gcnew Label();
            this->txtSubconjuntoUsuario = gcnew TextBox();
            this->btnClear = gcnew Button();
            this->btnCalcular = gcnew Button();

            // Propiedades
            this->lblReflexiva = gcnew Label();
            this->txtReflexiva = gcnew TextBox();
            this->lblAntisimetrica = gcnew Label();
            this->txtAntisimetrica = gcnew TextBox();
            this->lblTransitiva = gcnew Label();
            this->txtTransitiva = gcnew TextBox();

            // Diagrama de Hasse
            this->lblHasse = gcnew Label();
            this->txtConexiones = gcnew TextBox();
            this->btnHasse = gcnew Button();
            this->canvas = gcnew PictureBox();

            // --- Ubicación y configuración de controles ---
            // Número y divisores
            this->lblNum->Location = Point(10, 10);
            this->lblNum->Size = System::Drawing::Size(180, 20);
            this->lblNum->Text = L"INGRESE UN NÚMERO NATURAL:";
            this->txtNum->Location = Point(200, 10);
            this->txtNum->Size = System::Drawing::Size(50, 20);
            this->btnDivisores->Location = Point(260, 10);
            this->btnDivisores->Size = System::Drawing::Size(100, 23);
            this->btnDivisores->Text = L"Hallar Divisores";
            this->btnDivisores->Click += gcnew System::EventHandler(this, &MainForm::btnDivisores_Click);
            this->lblDivisores->Location = Point(10, 35);
            this->lblDivisores->Size = System::Drawing::Size(80, 20);
            this->lblDivisores->Text = L"DIVISORES:";
            this->lstDivisores->Location = Point(100, 35);
            this->lstDivisores->Size = System::Drawing::Size(100, 60);

            // Pares ordenados
            this->lblEjemplo->Location = Point(220, 35);
            this->lblEjemplo->Size = System::Drawing::Size(120, 20);
            this->lblEjemplo->Text = L"Ejemplo (a, b)";
            this->lblA->Location = Point(220, 60);
            this->lblA->Size = System::Drawing::Size(20, 20);
            this->lblA->Text = L"a =";
            this->txtA->Location = Point(245, 60);
            this->txtA->Size = System::Drawing::Size(40, 20);
            this->lblB->Location = Point(295, 60);
            this->lblB->Size = System::Drawing::Size(20, 20);
            this->lblB->Text = L"b =";
            this->txtB->Location = Point(320, 60);
            this->txtB->Size = System::Drawing::Size(40, 20);
            this->btnIngresarPar->Location = Point(370, 60);
            this->btnIngresarPar->Size = System::Drawing::Size(80, 23);
            this->btnIngresarPar->Text = L"Ingresar";
            this->btnIngresarPar->Click += gcnew System::EventHandler(this, &MainForm::btnIngresarPar_Click);
            this->lstPares->Location = Point(220, 90);
            this->lstPares->Size = System::Drawing::Size(230, 40);

            // Subconjuntos y relación
            this->lblSubconjuntoD->Location = Point(10, 100);
            this->lblSubconjuntoD->Size = System::Drawing::Size(100, 20);
            this->lblSubconjuntoD->Text = L"SUBCONJUNTO D:";
            this->txtSubconjuntoD->Location = Point(120, 100);
            this->txtSubconjuntoD->Size = System::Drawing::Size(330, 20);
            this->lblSubconjuntoUsuario->Location = Point(10, 130);
            this->lblSubconjuntoUsuario->Size = System::Drawing::Size(180, 20);
            this->lblSubconjuntoUsuario->Text = L"SUBCONJUNTO INGRESADO:";
            this->txtSubconjuntoUsuario->Location = Point(200, 130);
            this->txtSubconjuntoUsuario->Size = System::Drawing::Size(250, 20);
            this->btnClear->Location = Point(470, 100);
            this->btnClear->Size = System::Drawing::Size(60, 23);
            this->btnClear->Text = L"CLEAR";
            this->btnClear->Click += gcnew System::EventHandler(this, &MainForm::btnClear_Click);
            this->btnCalcular->Location = Point(470, 130);
            this->btnCalcular->Size = System::Drawing::Size(60, 23);
            this->btnCalcular->Text = L"CALCULAR";
            this->btnCalcular->Click += gcnew System::EventHandler(this, &MainForm::btnCalcular_Click);

            // Propiedades
            this->lblReflexiva->Location = Point(10, 160);
            this->lblReflexiva->Size = System::Drawing::Size(80, 20);
            this->lblReflexiva->Text = L"REFLEXIVA:";
            this->txtReflexiva->Location = Point(100, 160);
            this->txtReflexiva->Size = System::Drawing::Size(430, 20);
            this->txtReflexiva->ReadOnly = true;
            this->lblAntisimetrica->Location = Point(10, 190);
            this->lblAntisimetrica->Size = System::Drawing::Size(100, 20);
            this->lblAntisimetrica->Text = L"ANTISIMÉTRICA:";
            this->txtAntisimetrica->Location = Point(120, 190);
            this->txtAntisimetrica->Size = System::Drawing::Size(410, 20);
            this->txtAntisimetrica->ReadOnly = true;
            this->lblTransitiva->Location = Point(10, 220);
            this->lblTransitiva->Size = System::Drawing::Size(80, 20);
            this->lblTransitiva->Text = L"TRANSITIVA:";
            this->txtTransitiva->Location = Point(100, 220);
            this->txtTransitiva->Size = System::Drawing::Size(430, 20);
            this->txtTransitiva->ReadOnly = true;

            // Diagrama de Hasse
            this->lblHasse->Location = Point(10, 250);
            this->lblHasse->Size = System::Drawing::Size(150, 20);
            this->lblHasse->Text = L"DIAGRAMA DE HASSE:";
            this->txtConexiones->Location = Point(10, 270);
            this->txtConexiones->Size = System::Drawing::Size(520, 40);
            this->txtConexiones->Multiline = true;
            this->txtConexiones->ReadOnly = true;
            this->btnHasse->Location = Point(540, 270);
            this->btnHasse->Size = System::Drawing::Size(120, 30);
            this->btnHasse->Text = L"CALCULAR HASSE";
            this->btnHasse->Click += gcnew System::EventHandler(this, &MainForm::btnHasse_Click);
            this->canvas->BackColor = System::Drawing::Color::White;
            this->canvas->Location = Point(10, 320);
            this->canvas->Size = System::Drawing::Size(650, 300); // ¡Más alto!

            // MainForm
            this->ClientSize = System::Drawing::Size(680, 650); // ¡Más alto para acomodar canvas!
            this->Controls->Add(this->lblNum);
            this->Controls->Add(this->txtNum);
            this->Controls->Add(this->btnDivisores);
            this->Controls->Add(this->lblDivisores);
            this->Controls->Add(this->lstDivisores);
            this->Controls->Add(this->lblEjemplo);
            this->Controls->Add(this->lblA);
            this->Controls->Add(this->txtA);
            this->Controls->Add(this->lblB);
            this->Controls->Add(this->txtB);
            this->Controls->Add(this->btnIngresarPar);
            this->Controls->Add(this->lstPares);
            this->Controls->Add(this->lblSubconjuntoD);
            this->Controls->Add(this->txtSubconjuntoD);
            this->Controls->Add(this->lblSubconjuntoUsuario);
            this->Controls->Add(this->txtSubconjuntoUsuario);
            this->Controls->Add(this->btnClear);
            this->Controls->Add(this->btnCalcular);
            this->Controls->Add(this->lblReflexiva);
            this->Controls->Add(this->txtReflexiva);
            this->Controls->Add(this->lblAntisimetrica);
            this->Controls->Add(this->txtAntisimetrica);
            this->Controls->Add(this->lblTransitiva);
            this->Controls->Add(this->txtTransitiva);
            this->Controls->Add(this->lblHasse);
            this->Controls->Add(this->txtConexiones);
            this->Controls->Add(this->btnHasse);
            this->Controls->Add(this->canvas);
            this->Text = L"Diagrama de Hasse";
        }

        // Hallar divisores
        void btnDivisores_Click(Object^ sender, EventArgs^ e)
        {
            lstDivisores->Items->Clear();
            elementos->Clear();
            pares->Clear(); // Limpiar pares anteriores
            lstPares->Items->Clear();

            int num = toInt(txtNum->Text);
            if (num <= 0) {
                MessageBox::Show("Ingrese un número natural mayor que 0.");
                return;
            }

            // Hallar divisores
            for (int i = 1; i <= num; ++i)
                if (num % i == 0) {
                    lstDivisores->Items->Add(i);
                    elementos->Add(i);
                }

            txtSubconjuntoD->Text = "D = { ";
            for each (int e in elementos)
                txtSubconjuntoD->Text += e.ToString() + " ";
            txtSubconjuntoD->Text += "}";

            // Generar automáticamente la relación de divisibilidad (a | b) con a ≠ b
            for each (int a in elementos) {
                for each (int b in elementos) {
                    if (a != b && b % a == 0) { // a divide a b
                        pares->Add(gcnew Tuple<int, int>(a, b));
                        lstPares->Items->Add("(" + a.ToString() + ", " + b.ToString() + ")");
                    }
                }
            }

            txtSubconjuntoUsuario->Text = "R = { ";
            for each (Tuple<int, int> ^ t in pares)
                txtSubconjuntoUsuario->Text += "(" + t->Item1.ToString() + ", " + t->Item2.ToString() + ") ";
            txtSubconjuntoUsuario->Text += "}";

            // Opcional: mostrar mensaje
            MessageBox::Show("Relación de divisibilidad generada automáticamente para " + num.ToString() + ".");
        }

        // Ingresar par ordenado
        void btnIngresarPar_Click(Object^ sender, EventArgs^ e)
        {
            int a, b;
            if (Int32::TryParse(txtA->Text, a) && Int32::TryParse(txtB->Text, b)) {
                pares->Add(gcnew Tuple<int, int>(a, b));
                lstPares->Items->Add("(" + a.ToString() + ", " + b.ToString() + ")");
                txtA->Clear();
                txtB->Clear();
                txtSubconjuntoUsuario->Text = "R = { ";
                for each (Tuple<int, int> ^ t in pares)
                    txtSubconjuntoUsuario->Text += "(" + t->Item1.ToString() + ", " + t->Item2.ToString() + ") ";
                txtSubconjuntoUsuario->Text += "}";
            }
        }

        // Limpiar todo
        void btnClear_Click(Object^ sender, EventArgs^ e)
        {
            txtNum->Clear();
            lstDivisores->Items->Clear();
            elementos->Clear();
            txtA->Clear();
            txtB->Clear();
            lstPares->Items->Clear();
            pares->Clear();
            txtSubconjuntoD->Clear();
            txtSubconjuntoUsuario->Clear();
            txtReflexiva->Clear();
            txtAntisimetrica->Clear();
            txtTransitiva->Clear();
            txtConexiones->Clear();
            canvas->Refresh();
        }

        // Calcular propiedades
        void btnCalcular_Click(Object^ sender, EventArgs^ e)
        {
            if (elementos->Count == 0 || pares->Count == 0) {
                MessageBox::Show("Debe cargar un conjunto y definir al menos un par ordenado.");
                return;
            }

            std::vector<int> elems;
            for each (int e in elementos) elems.push_back(e);
            std::vector<std::pair<int, int>> rels;
            for each (Tuple<int, int> ^ t in pares) rels.push_back(std::make_pair(t->Item1, t->Item2));
            Relacion rel(rels, elems);

            txtReflexiva->Text = rel.esReflexiva() ? "Es reflexiva." : "No es reflexiva.";
            txtAntisimetrica->Text = rel.esAntisimetrica() ? "Es antisimétrica." : "No es antisimétrica.";
            txtTransitiva->Text = rel.esTransitiva() ? "Es transitiva." : "No es transitiva.";
        }

        // Dibujar el diagrama de Hasse (AJUSTADO AL ESTILO DE LA IMAGEN)
        void btnHasse_Click(Object^ sender, EventArgs^ e)
        {
            if (elementos->Count == 0 || pares->Count == 0) {
                MessageBox::Show("Debe cargar un conjunto y definir al menos un par ordenado.");
                return;
            }

            // Convertir a C++ std
            std::vector<int> elems;
            for each (int e in elementos) elems.push_back(e);
            std::vector<std::pair<int, int>> rels;
            for each (Tuple<int, int> ^ t in pares) rels.push_back(std::make_pair(t->Item1, t->Item2));
            Relacion rel(rels, elems);
            vector<vector<int>> m = rel.matrizHasse();

            // Mostrar conexiones
            txtConexiones->Clear();
            txtConexiones->AppendText("Diagrama de Hasse:\r\n");
            for (int i = 0; i < rel.n; ++i) {
                for (int j = 0; j < rel.n; ++j) {
                    if (m[i][j] == 1) {
                        txtConexiones->AppendText(elems[i].ToString() + " cubre a " + elems[j].ToString() + "\r\n");
                    }
                }
            }

            // Calcular niveles: nivel 0 = máximos (sin sucesores) → arriba
            vector<int> nivel(rel.n, -1);
            bool cambiado = true;

            // Paso 1: Asignar nivel 0 a elementos sin sucesores
            while (cambiado) {
                cambiado = false;
                for (int i = 0; i < rel.n; i++) {
                    if (nivel[i] != -1) continue;
                    bool tieneSucesor = false;
                    for (int j = 0; j < rel.n; j++) {
                        if (m[i][j] == 1) {
                            tieneSucesor = true;
                            break;
                        }
                    }
                    if (!tieneSucesor) {
                        nivel[i] = 0;
                        cambiado = true;
                    }
                }
            }

            // Paso 2: Asignar niveles al resto
            int maxNivel = 0;
            do {
                cambiado = false;
                for (int i = 0; i < rel.n; i++) {
                    if (nivel[i] != -1) continue;

                    int maxNivelSucesor = -1;
                    for (int j = 0; j < rel.n; j++) {
                        if (m[i][j] == 1 && nivel[j] != -1) {
                            if (nivel[j] > maxNivelSucesor) {
                                maxNivelSucesor = nivel[j];
                            }
                        }
                    }

                    if (maxNivelSucesor != -1) {
                        nivel[i] = maxNivelSucesor + 1;
                        if (nivel[i] > maxNivel) {
                            maxNivel = nivel[i];
                        }
                        cambiado = true;
                    }
                }
            } while (cambiado);

            // Agrupar por nivel
            vector<vector<int>> niveles(maxNivel + 1);
            for (int i = 0; i < rel.n; i++) {
                if (nivel[i] >= 0 && nivel[i] <= maxNivel) {
                    niveles[nivel[i]].push_back(i);
                }
            }

            // Dibujar
            Graphics^ g = canvas->CreateGraphics();
            g->Clear(Color::White);
            g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
            int width = canvas->Width;
            int height = canvas->Height;
            Dictionary<int, Point>^ posiciones = gcnew Dictionary<int, Point>();

            // Dibujar niveles con márgenes
            for (int l = 0; l <= maxNivel; l++) {
                int y = 40 + l * ((height - 80) / (maxNivel + 1)); // Margen top/bottom
                int count = (int)niveles[l].size();
                for (int k = 0; k < count; k++) {
                    int idx = niveles[l][k];
                    int x = 40 + (k + 1) * (width - 80) / (count + 1); // Margen left/right
                    posiciones[idx] = Point(x, y);

                    // Dibujar un pequeño punto (como en los ejemplos)
                    g->FillEllipse(Brushes::Black, x - 2, y - 2, 4, 4);

                    // Etiqueta debajo del punto
                    String^ label = elems[idx].ToString();
                    g->DrawString(label, gcnew Drawing::Font("Arial", 10), Brushes::Black, x - 8, y + 5);
                }
            }

            // Dibujar aristas (solo cubrimiento)
            Pen^ lapiz = gcnew Pen(Color::Black, 1);
            for (int i = 0; i < rel.n; i++) {
                for (int j = 0; j < rel.n; j++) {
                    if (m[i][j] == 1) {
                        Point p1 = posiciones[i];
                        Point p2 = posiciones[j];
                        g->DrawLine(lapiz, p1, p2);
                    }
                }
            }
        }
    };
}