# Simulator Misiune Spatiala - Proiect POO (Tema 3)

# Raport Tehnic

---

## 1. Introducere si Tema Proiectului
Proiectul de fata reprezinta o simulare numerica si algoritmica a unei misiuni spatiale complexe (destinatia implicita fiind planeta Marte). Obiectivul principal al aplicatiei este modelarea interactiunilor dintre subsistemele critice ale unei nave spatiale, gestionarea resurselor vitale, monitorizarea echipajului uman in conditii de stres extrem si procesarea evenimentelor neprevazute (defectiuni, impacturi sau anomalii de mediu) care pot compromite succesul operatiunii.

Tema aleasa ofera un cadru fertil pentru aplicarea conceptelor avansate de Programare Orientata pe Obiecte. O nava spatiala este, prin definitie, un sistem de sisteme (System of Systems). Fiecare componenta mecanica sau electronica poseda stare proprie (procent de functionalitate, consum energetic, eticheta de identificare) si comportament specific, elemente care justifica utilizarea design pattern-urilor pentru decuplarea logicii de business si eficientizarea arhitecturii software.

---

## 2. Arhitectura Initiala vs. Refactorizarea Structurala (Modificari fata de Etapa 2)

### 2.1 Limitari in Etapele Precedente
In fazele initiale de dezvoltare (Proiectul 2), arhitectura codului suferea de o cuplare stransa si de o fragmentare organizatorica accentuata. Toate fisierele de tip Header (`.h`) si fisierele de implementare (`.cpp`) se aflau stocate intr-un singur director radacina. Aceasta abordare rudimentara genera dificultati majore in gestionarea dependentelor pe masura ce numarul de clase a depasit pragul de 10 entitati distincte.

Mai mult, procesul de compilare se baza pe comenzi manuale in terminal sau pe scripturi locale rigide, dependente de sistemul de operare. Legaturile dintre module nu erau evidente, iar includerea fisierelor se facea prin cai relative ambigue.

### 2.2 Noua Structura Profesionala pe Module
Pentru remedierea acestor deficiente structurale, in cadrul etapei actuale s-a implementat o reorganizare completa a proiectului pe baza a doua directoare cu semantici dedicate:
1. **`headers/`**: Acest director centralizeaza exclusiv specificatiile si definitiile claselor (fisierele `.h`), actionand ca un contract public intre module.
2. **`src/`**: Acest director izoleaza logica interna de executie si detaliile de implementare (fisierele `.cpp`).

Prin separarea clara a interfetelor de mecanismele de executie, s-a obtinut o costructie curata, facilitand mentenanta codului. Aceasta structura este orchestrata prin intermediul unui sistem modern de automatizare a compilarii: **CMake**. 

---

## 3. Analiza Detaliata a Design Pattern-urilor Introduse (Tema 3)

Pentru atingerea obiectivelor de extensibilitate si abstractizare impuse in aceasta etapa, au fost introduse tipare de proiectare consacrate (Design Patterns), redenumite contextual.

### 3.1 Design Pattern-ul Creational: `ComponentaFac` (Factory Pattern)

#### Problematica
In versiunile anterioare, adaugarea unei componente noi in cadrul centrului de control din `main.cpp` necesita cunoasterea detaliata a constructorilor specifici claselor derivate (`MotorPropulsie`, `SenzorExplorare`, `SistemSuportViata`). Acest lucru ducea la un cod redundant, greu de extins, deoarece orice modificare in semnatura unui constructor forta modificari in lant in toate punctele de instantiere.

#### Solutie si Implementare
S-a introdus clasa statica `ComponentaFac`, care implementeaza tiparul *Simple Factory*. Aceasta expune o singura metoda publica, `addComp()`, care primeste ca argumente tipul componentei sub forma de sir de caractere si o eticheta de identificare.

#### Mecanism POO si Avantaje
Clasa ascunde complet logica de selectie si parametrizare a obiectelor. Alocarea se face dinamic, returnand un pointer inteligent de tip std::unique_ptr<Componenta>. Acest aspect valorifica la maximum Polimorfismul la rulare: desi main.cpp interactioneaza doar cu tipul abstract baza Componenta, comportamentul la apelarea metodelor virtuale va fi cel specific clasei derivate concrete. Extinderea proiectului cu o noua componenta implica acum doar adaugarea unei ramuri else if in interiorul factory-ului, lasand restul aplicatiei neatins.

### 3.2 Design Pattern-ul Creational/Gestiune: LogCentral

#### Problematica
Un sistem de monitorizare spatiala genereaza fluxuri continue de date din surse diverse (mesaje de eroare de la motor, alerte de sanatate de la echipaj, mesaje logistice din functia main). Daca fiecare modul ar detine propria instanta de scriere sau daca am transmite un obiect de jurnalizare prin referinta catre toate functiile, codul ar deveni aglomerat, ineficient si predispus la coruperea datelor sau la deschiderea multipla a acelorasi descriptori de fisiere.

#### Solutie si Implementare
S-a implementat clasa LogCentral folosind sablonul Singleton. Constructorul implicit a fost declarat in sectiunea private, interzicand instantierea directa din exterior. Constructorul de copiere si operatorul de atribuire au fost stersi in mod explicit prin directiva = delete pentru a preveni duplicarea accidentala a obiectului in memorie.

#### Mecanism POO si Avantaje
Accesul la instanta unica se face prin metoda statica inst(), care declara o variabila statica locala. Standardul C++ garanteaza ca initializarea acestei variabile este thread-safe si are loc doar la primul apel. Acest pattern ofera un punct global de acces pentru logarea evenimentelor critice ale navei, asigurand coerenta datelor pe parcursul intregului ciclu de viata al simularii.

---

## 4. Programarea Generica: Clase si Functii Template
Pentru a demonstra capabilitatile de reutilizare a codului la compilare si pentru a evita duplicarea structurilor de date, s-au introdus mecanisme de programare generica.

### 4.1 Clasa Template SisStocare
Nava spatiala contine diferite tipuri de stocuri: unelte mecanice (reprezentate ca stringuri), coordonate de urgenta (obiecte complexe) sau coduri logistice numerice (intregi). In loc sa scriem cate o clasa separata pentru fiecare tip de container (dep, depozCoduri), s-a definit clasa generica template <typename T> class SisStocare.
Aceasta incapsuleaza un vector de tip generic std::vector<T> si ofera metode uniforme precum adElment() si dimensiune(). Instantierea se face la compilare pentru tipurile specifice (SisStocare<std::string> si SisStocare<int>), compilatorul generand cod masina optimizat pentru fiecare varianta, eliminand overhead-ul de performanta specific polimorfismului dinamic.

---

## 5. Concluzii
Actuala iteratie a proiectului transforma o aplicatie monolitica si rigida intr-un sistem software modular, configurat dupa standardele industriei. Utilizarea sabloanelor de proiectare creare si a programarii generice demonstreaza o intelegere profunda a paradigmelor POO, oferind o baza solida, stabila si usor de prezentat in cadrul evaluarii finale.

---

## 6. Bibliografie

Documentatia Oficiala CMake (2026): https://cmake.org/documentation/