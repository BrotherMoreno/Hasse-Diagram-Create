#pragma once
#include <vector>
#include <string>
#include <msclr/marshal_cppstd.h>
#include <algorithm>
#include <queue>
#include <cmath>

namespace HasseApp {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Collections::Generic;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;

    // Clase para relaciones
    class Relacion {
    public:
        std::vector<std::pair<std::string, std::string>> pares;
        int n;
        std::vector<std::string> elementos;

        Relacion(const std::vector<std::pair<std::string, std::string>>& p, const std::vector<std::string>& elems)
            : pares(p), elementos(elems), n((int)elems.size()) {
        }

        // Matriz de adyacencia
        std::vector<std::vector<int>> matriz() const {
            std::vector<std::vector<int>> m(n, std::vector<int>(n, 0));
            for (auto& par : pares) {
                auto it1 = std::find(elementos.begin(), elementos.end(), par.first);
                auto it2 = std::find(elementos.begin(), elementos.end(), par.second);
                if (it1 != elementos.end() && it2 != elementos.end()) {
                    int i = it1 - elementos.begin();
                    int j = it2 - elementos.begin();
                    m[i][j] = 1;
                }
            }
            return m;
        }

        // Reflexiva
        bool esReflexiva() const {
            for (int i = 0; i < n; ++i) {
                if (std::find(pares.begin(), pares.end(), std::make_pair(elementos[i], elementos[i])) == pares.end())
                    return false;
            }
            return true;
        }

        // Antisimétrica
        bool esAntisimetrica() const {
            for (auto& par : pares) {
                if (par.first != par.second) {
                    if (std::find(pares.begin(), pares.end(), std::make_pair(par.second, par.first)) != pares.end())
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
                        if (std::find(pares.begin(), pares.end(), std::make_pair(a.first, b.second)) == pares.end())
                            return false;
                    }
                }
            }
            return true;
        }

        // Elimina reflexivos y transitivos para Hasse
        std::vector<std::vector<int>> matrizHasse() const {
            std::vector<std::vector<int>> m = matriz();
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
        // Sección de ingreso de elementos
        Label^ lblElemento;
        TextBox^ txtElemento;
        Button^ btnAgregarElemento;
        Label^ lblElementos;
        ListBox^ lstElementos;

        // Sección de pares ordenados
        Label^ lblEjemplo;
        Label^ lblA;
        Label^ lblB;
        TextBox^ txtA;
        TextBox^ txtB;
        Button^ btnIngresarPar;
        ListBox^ lstPares;

        // Subconjuntos y relación
        Label^ lblConjunto;
        TextBox^ txtConjunto;
        Label^ lblRelacion;
        TextBox^ txtRelacion;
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

        // Diagrama Dirigido
        Label^ lblDigraph;
        Button^ btnDigraph;
        PictureBox^ canvasDigraph;
        PictureBox^ canvasHasse;

        // Datos internos
        List<String^>^ elementos;
        List<Tuple<String^, String^>^>^ pares;

    public:
        MainForm(void)
        {
            elementos = gcnew List<String^>();
            pares = gcnew List<Tuple<String^, String^>^>();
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
            // Ingreso de elementos
            this->lblElemento = gcnew Label();
            this->txtElemento = gcnew TextBox();
            this->btnAgregarElemento = gcnew Button();
            this->lblElementos = gcnew Label();
            this->lstElementos = gcnew ListBox();

            // Pares ordenados
            this->lblEjemplo = gcnew Label();
            this->lblA = gcnew Label();
            this->lblB = gcnew Label();
            this->txtA = gcnew TextBox();
            this->txtB = gcnew TextBox();
            this->btnIngresarPar = gcnew Button();
            this->lstPares = gcnew ListBox();

            // Conjunto y relación
            this->lblConjunto = gcnew Label();
            this->txtConjunto = gcnew TextBox();
            this->lblRelacion = gcnew Label();
            this->txtRelacion = gcnew TextBox();
            this->btnClear = gcnew Button();
            this->btnCalcular = gcnew Button();

            // Propiedades
            this->lblReflexiva = gcnew Label();
            this->txtReflexiva = gcnew TextBox();
            this->lblAntisimetrica = gcnew Label();
            this->txtAntisimetrica = gcnew TextBox();
            this->lblTransitiva = gcnew Label();
            this->txtTransitiva = gcnew TextBox();

            // Diagrama Dirigido
            this->lblDigraph = gcnew Label();
            this->btnDigraph = gcnew Button();
            this->canvasDigraph = gcnew PictureBox();

            // Diagrama de Hasse
            this->lblHasse = gcnew Label();
            this->txtConexiones = gcnew TextBox();
            this->btnHasse = gcnew Button();
            this->canvasHasse = gcnew PictureBox();

            // --- Ubicación y configuración de controles ---
            // Elementos
            this->lblElemento->Location = Point(10, 10);
            this->lblElemento->Size = System::Drawing::Size(180, 20);
            this->lblElemento->Text = L"INGRESE UN ELEMENTO (NÚMERO O LETRA):";
            this->txtElemento->Location = Point(200, 10);
            this->txtElemento->Size = System::Drawing::Size(50, 20);
            this->btnAgregarElemento->Location = Point(260, 10);
            this->btnAgregarElemento->Size = System::Drawing::Size(100, 23);
            this->btnAgregarElemento->Text = L"Agregar Elemento";
            this->btnAgregarElemento->Click += gcnew System::EventHandler(this, &MainForm::btnAgregarElemento_Click);
            this->lblElementos->Location = Point(10, 35);
            this->lblElementos->Size = System::Drawing::Size(80, 20);
            this->lblElementos->Text = L"ELEMENTOS:";
            this->lstElementos->Location = Point(100, 35);
            this->lstElementos->Size = System::Drawing::Size(100, 60);

            // Pares ordenados
            this->lblEjemplo->Location = Point(220, 35);
            this->lblEjemplo->Size = System::Drawing::Size(120, 20);
            this->lblEjemplo->Text = L"agregar dependencias";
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

            // Conjunto y relación
            this->lblConjunto->Location = Point(10, 100);
            this->lblConjunto->Size = System::Drawing::Size(100, 20);
            this->lblConjunto->Text = L"CONJUNTO:";
            this->txtConjunto->Location = Point(120, 100);
            this->txtConjunto->Size = System::Drawing::Size(330, 20);
            this->lblRelacion->Location = Point(10, 130);
            this->lblRelacion->Size = System::Drawing::Size(180, 20);
            this->lblRelacion->Text = L"RELACIÓN:";
            this->txtRelacion->Location = Point(200, 130);
            this->txtRelacion->Size = System::Drawing::Size(250, 20);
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

            // Diagrama Dirigido
            this->lblDigraph->Location = Point(10, 250);
            this->lblDigraph->Size = System::Drawing::Size(150, 20);
            this->lblDigraph->Text = L"DIAGRAMA DIRIGIDO:";
            this->btnDigraph->Location = Point(170, 250);
            this->btnDigraph->Size = System::Drawing::Size(120, 30);
            this->btnDigraph->Text = L"CALCULAR DIGRAFO";
            this->btnDigraph->Click += gcnew System::EventHandler(this, &MainForm::btnDigraph_Click);
            this->canvasDigraph->BackColor = System::Drawing::Color::White;
            this->canvasDigraph->Location = Point(10, 290);
            this->canvasDigraph->Size = System::Drawing::Size(650, 300);

            // Diagrama de Hasse
            this->lblHasse->Location = Point(10, 600);
            this->lblHasse->Size = System::Drawing::Size(150, 20);
            this->lblHasse->Text = L"DIAGRAMA DE HASSE:";
            this->txtConexiones->Location = Point(170, 600);
            this->txtConexiones->Size = System::Drawing::Size(360, 40);
            this->txtConexiones->Multiline = true;
            this->txtConexiones->ReadOnly = true;
            this->btnHasse->Location = Point(540, 600);
            this->btnHasse->Size = System::Drawing::Size(120, 30);
            this->btnHasse->Text = L"CALCULAR HASSE";
            this->btnHasse->Click += gcnew System::EventHandler(this, &MainForm::btnHasse_Click);
            this->canvasHasse->BackColor = System::Drawing::Color::White;
            this->canvasHasse->Location = Point(10, 650);
            this->canvasHasse->Size = System::Drawing::Size(650, 300);

            // MainForm
            this->ClientSize = System::Drawing::Size(680, 1000);
            this->Controls->Add(this->lblElemento);
            this->Controls->Add(this->txtElemento);
            this->Controls->Add(this->btnAgregarElemento);
            this->Controls->Add(this->lblElementos);
            this->Controls->Add(this->lstElementos);
            this->Controls->Add(this->lblEjemplo);
            this->Controls->Add(this->lblA);
            this->Controls->Add(this->txtA);
            this->Controls->Add(this->lblB);
            this->Controls->Add(this->txtB);
            this->Controls->Add(this->btnIngresarPar);
            this->Controls->Add(this->lstPares);
            this->Controls->Add(this->lblConjunto);
            this->Controls->Add(this->txtConjunto);
            this->Controls->Add(this->lblRelacion);
            this->Controls->Add(this->txtRelacion);
            this->Controls->Add(this->btnClear);
            this->Controls->Add(this->btnCalcular);
            this->Controls->Add(this->lblReflexiva);
            this->Controls->Add(this->txtReflexiva);
            this->Controls->Add(this->lblAntisimetrica);
            this->Controls->Add(this->txtAntisimetrica);
            this->Controls->Add(this->lblTransitiva);
            this->Controls->Add(this->txtTransitiva);
            this->Controls->Add(this->lblDigraph);
            this->Controls->Add(this->btnDigraph);
            this->Controls->Add(this->canvasDigraph);
            this->Controls->Add(this->lblHasse);
            this->Controls->Add(this->txtConexiones);
            this->Controls->Add(this->btnHasse);
            this->Controls->Add(this->canvasHasse);
            this->Text = L"Diagrama de Hasse y Digraph";
        }

        // Agregar elemento
        void btnAgregarElemento_Click(Object^ sender, EventArgs^ e)
        {
            String^ elem = txtElemento->Text->Trim();
            if (!String::IsNullOrEmpty(elem) && !elementos->Contains(elem)) {
                elementos->Add(elem);
                lstElementos->Items->Add(elem);
                txtElemento->Clear();
                ActualizarConjunto();
            }
            else {
                MessageBox::Show("Elemento inválido o ya existe.");
            }
        }

        // Ingresar par ordenado
        void btnIngresarPar_Click(Object^ sender, EventArgs^ e)
        {
            String^ a = txtA->Text->Trim();
            String^ b = txtB->Text->Trim();
            if (!String::IsNullOrEmpty(a) && !String::IsNullOrEmpty(b) && elementos->Contains(a) && elementos->Contains(b)) {
                Tuple<String^, String^>^ par = gcnew Tuple<String^, String^>(a, b);
                if (!pares->Contains(par)) {
                    pares->Add(par);
                    lstPares->Items->Add("(" + a + ", " + b + ")");
                    txtA->Clear();
                    txtB->Clear();
                    ActualizarRelacion();
                }
            }
            else {
                MessageBox::Show("Elementos no válidos o no existen en el conjunto.");
            }
        }

        // Actualizar texto del conjunto
        void ActualizarConjunto() {
            txtConjunto->Text = "Conjunto = { ";
            for each(String ^ el in elementos)
                txtConjunto->Text += el + " ";
            txtConjunto->Text += "}";
        }

        // Actualizar texto de la relación
        void ActualizarRelacion() {
            txtRelacion->Text = "R = { ";
            for each(Tuple<String^, String^> ^ t in pares)
                txtRelacion->Text += "(" + t->Item1 + ", " + t->Item2 + ") ";
            txtRelacion->Text += "}";
        }

        // Limpiar todo
        void btnClear_Click(Object^ sender, EventArgs^ e)
        {
            txtElemento->Clear();
            lstElementos->Items->Clear();
            elementos->Clear();
            txtA->Clear();
            txtB->Clear();
            lstPares->Items->Clear();
            pares->Clear();
            txtConjunto->Clear();
            txtRelacion->Clear();
            txtReflexiva->Clear();
            txtAntisimetrica->Clear();
            txtTransitiva->Clear();
            txtConexiones->Clear();
            canvasDigraph->Refresh();
            canvasHasse->Refresh();
        }

        // Calcular propiedades
        void btnCalcular_Click(Object^ sender, EventArgs^ e)
        {
            if (elementos->Count == 0 || pares->Count == 0) {
                MessageBox::Show("Debe definir un conjunto y al menos un par ordenado.");
                return;
            }

            std::vector<std::string> elems;
            for each(String ^ el in elementos) elems.push_back(msclr::interop::marshal_as<std::string>(el));
            std::vector<std::pair<std::string, std::string>> rels;
            for each(Tuple<String^, String^> ^ t in pares) rels.push_back(std::make_pair(msclr::interop::marshal_as<std::string>(t->Item1), msclr::interop::marshal_as<std::string>(t->Item2)));
            Relacion rel(rels, elems);

            txtReflexiva->Text = rel.esReflexiva() ? "Es reflexiva." : "No es reflexiva.";
            txtAntisimetrica->Text = rel.esAntisimetrica() ? "Es antisimétrica." : "No es antisimétrica.";
            txtTransitiva->Text = rel.esTransitiva() ? "Es transitiva." : "No es transitiva.";
        }

        // Dibujar el diagrama dirigido (digraph) - incluye todos los arcos
        void btnDigraph_Click(Object^ sender, EventArgs^ e)
        {
            if (elementos->Count == 0 || pares->Count == 0) {
                MessageBox::Show("Debe definir un conjunto y al menos un par ordenado.");
                return;
            }

            // Convertir a C++ std
            std::vector<std::string> elems;
            for each(String ^ el in elementos) elems.push_back(msclr::interop::marshal_as<std::string>(el));
            std::vector<std::pair<std::string, std::string>> rels;
            for each(Tuple<String^, String^> ^ t in pares) rels.push_back(std::make_pair(msclr::interop::marshal_as<std::string>(t->Item1), msclr::interop::marshal_as<std::string>(t->Item2)));
            Relacion rel(rels, elems);
            std::vector<std::vector<int>> m = rel.matriz();

            // Calcular posiciones (layout simple en círculo para digraph)
            Graphics^ g = canvasDigraph->CreateGraphics();
            g->Clear(Color::White);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            int width = canvasDigraph->Width;
            int height = canvasDigraph->Height;
            Dictionary<int, Point>^ posiciones = gcnew Dictionary<int, Point>();
            double radio = Math::Min(width, height) / 2.5;
            Point centro = Point(width / 2, height / 2);
            float nodeRadius = 10.0f; // Radio de los nodos

            for (int i = 0; i < rel.n; ++i) {
                double angulo = 2 * Math::PI * i / rel.n;
                int x = (int)(centro.X + radio * Math::Cos(angulo));
                int y = (int)(centro.Y + radio * Math::Sin(angulo));
                posiciones[i] = Point(x, y);

                // Dibujar nodo
                g->FillEllipse(Brushes::LightBlue, x - nodeRadius, y - nodeRadius, 2 * nodeRadius, 2 * nodeRadius);
                g->DrawString(gcnew String(elems[i].c_str()), gcnew Drawing::Font("Arial", 8), Brushes::Black, x - 8, y - 8);
            }

            // Dibujar bucles (self-loops) con flecha más abierta
            Pen^ lapiz = gcnew Pen(Color::Black, 1);
            lapiz->EndCap = LineCap::ArrowAnchor;
            for (int i = 0; i < rel.n; i++) {
                if (m[i][i] == 1) {
                    Point p1 = posiciones[i];
                    // Ajustar puntos de control para un bucle más abierto
                    float loopOffset = 40.0f; // Incrementado para un bucle más grande
                    array<PointF>^ loopPoints = gcnew array<PointF>(4) {
                        PointF(static_cast<float>(p1.X), static_cast<float>(p1.Y - nodeRadius)), // Iniciar en el borde superior
                            PointF(static_cast<float>(p1.X - loopOffset), static_cast<float>(p1.Y - loopOffset * 1.5f)), // Control point 1
                            PointF(static_cast<float>(p1.X + loopOffset), static_cast<float>(p1.Y - loopOffset * 1.5f)), // Control point 2
                            PointF(static_cast<float>(p1.X), static_cast<float>(p1.Y - nodeRadius - 1)) // Terminar justo antes del borde
                    };
                    g->DrawBeziers(lapiz, loopPoints);
                }
            }

            // Dibujar aristas no-reflexivas
            for (int i = 0; i < rel.n; i++) {
                for (int j = 0; j < rel.n; j++) {
                    if (i != j && m[i][j] == 1) {
                        Point p1 = posiciones[i];
                        Point p2 = posiciones[j];
                        Pen^ pen = gcnew Pen(Color::Black, 1);
                        pen->EndCap = LineCap::ArrowAnchor;

                        // Calcular puntos en el borde de los círculos
                        float dx = static_cast<float>(p2.X - p1.X);
                        float dy = static_cast<float>(p2.Y - p1.Y);
                        float length = Math::Sqrt(dx * dx + dy * dy);
                        if (length == 0) continue;
                        float ux = dx / length;
                        float uy = dy / length;

                        // Ajustar puntos de inicio y fin para que estén en el borde de los círculos
                        PointF start = PointF(p1.X + ux * nodeRadius, p1.Y + uy * nodeRadius);
                        PointF end = PointF(p2.X - ux * (nodeRadius + 1), p2.Y - uy * (nodeRadius + 1)); // +1 para evitar entrar en el círculo

                        if (m[j][i] == 1) {
                            // Dependencia mutua: flechas curvas
                            float px = -uy;
                            float py = ux;
                            float offset = 10.0f; // Offset para curva
                            array<PointF>^ points = gcnew array<PointF>(4) {
                                start,
                                    PointF(start.X + dx / 3 + px * offset, start.Y + dy / 3 + py * offset),
                                    PointF(end.X - dx / 3 + px * offset, end.Y - dy / 3 + py * offset),
                                    end
                            };
                            g->DrawBeziers(pen, points);
                        }
                        else {
                            // Unidireccional: línea recta entre bordes
                            g->DrawLine(pen, start, end);
                        }
                    }
                }
            }
        }

        // Dibujar el diagrama de Hasse
        void btnHasse_Click(Object^ sender, EventArgs^ e)
        {
            if (elementos->Count == 0 || pares->Count == 0) {
                MessageBox::Show("Debe definir un conjunto y al menos un par ordenado.");
                return;
            }

            // Convertir a C++ std
            std::vector<std::string> elems;
            for each(String ^ el in elementos) elems.push_back(msclr::interop::marshal_as<std::string>(el));
            std::vector<std::pair<std::string, std::string>> rels;
            for each(Tuple<String^, String^> ^ t in pares) rels.push_back(std::make_pair(msclr::interop::marshal_as<std::string>(t->Item1), msclr::interop::marshal_as<std::string>(t->Item2)));
            Relacion rel(rels, elems);
            std::vector<std::vector<int>> m = rel.matrizHasse();

            // Mostrar conexiones
            txtConexiones->Clear();
            txtConexiones->AppendText("Diagrama de Hasse:\r\n");
            for (int i = 0; i < rel.n; ++i) {
                for (int j = 0; j < rel.n; ++j) {
                    if (m[i][j] == 1) {
                        txtConexiones->AppendText(gcnew String(elems[i].c_str()) + " cubre a " + gcnew String(elems[j].c_str()) + "\r\n");
                    }
                }
            }

            // Calcular niveles: nivel 0 = minimales (sin predecesores) -> abajo
            std::vector<int> nivel(rel.n, -1);
            std::queue<int> q;

            // Inicializar indegrees para topological sort like
            std::vector<int> indegree(rel.n, 0);
            for (int j = 0; j < rel.n; ++j) {
                for (int i = 0; i < rel.n; ++i) {
                    if (m[i][j] == 1) {
                        indegree[j]++;
                    }
                }
            }

            // Inicializar nivel 0 para nodos sin predecesores
            for (int i = 0; i < rel.n; ++i) {
                if (indegree[i] == 0) {
                    q.push(i);
                    nivel[i] = 0;
                }
            }

            int maxNivel = 0;
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (int v = 0; v < rel.n; ++v) {
                    if (m[u][v] == 1) {
                        indegree[v]--;
                        if (indegree[v] == 0) {
                            q.push(v);
                            nivel[v] = nivel[u] + 1;
                            if (nivel[v] > maxNivel) maxNivel = nivel[v];
                        }
                    }
                }
            }

            // Agrupar por nivel
            std::vector<std::vector<int>> niveles(maxNivel + 1);
            for (int i = 0; i < rel.n; i++) {
                if (nivel[i] >= 0) niveles[nivel[i]].push_back(i);
            }

            // Dibujar
            Graphics^ g = canvasHasse->CreateGraphics();
            g->Clear(Color::White);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            int width = canvasHasse->Width;
            int height = canvasHasse->Height;
            Dictionary<int, Point>^ posiciones = gcnew Dictionary<int, Point>();

            // Dibujar niveles con márgenes (nivel 0 abajo)
            for (int l = 0; l <= maxNivel; l++) {
                int y = height - 40 - l * ((height - 80) / (maxNivel > 0 ? maxNivel : 1));
                int count = (int)niveles[l].size();
                if (count == 0) continue;
                int spacing = (count > 1) ? (width - 80) / (count - 1) : 0;
                for (int k = 0; k < count; k++) {
                    int idx = niveles[l][k];
                    int x;
                    if (count == 1) {
                        x = width / 2;
                    }
                    else {
                        x = 40 + k * spacing;
                    }
                    posiciones[idx] = Point(x, y);

                    // Dibujar un pequeño punto
                    g->FillEllipse(Brushes::Black, x - 2, y - 2, 4, 4);

                    // Etiqueta debajo del punto
                    String^ label = gcnew String(elems[idx].c_str());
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