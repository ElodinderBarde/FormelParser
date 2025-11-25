Dieses Projekt ist aus folgender Aufgabe entstanden:


# Aufgabenstellung



Erstelle ein Programm, welches eine Formel berechnet und das Resultat anzeigt. 

Details: 


- Erlaubte Zeichen: Positive und negative Fliesspunktzahlen, Grundrechenarten, Klammern
- Optional: Prüfe die Eingabe
- Beispiele: 
  > 2+397*4
  > 3.45/1.5+2
  > 5-7*-(31+134)
  > 
  > optional:   5*-(3-12)-15+(-(2+3)*(6-2)+12) 



## Erweiterte Aufgabenstellung

Der Formelparser soll noch mächtiger werden. Es sollen weitere Operationen ermöglicht und weitere Operationszeichen erlaubt werden. 


Es gibt weitere Operationszeichen, welche auch erkannt werden sollen: 
- Multiplikation: ∙,∗,×
- Division: /, ÷, :

Es gibt weitere Operationen, die einen sehr ähnlichen Aufbau haben und damit leicht integriert werden können: Potenzieren (^) und Modulo (%). 

Wie müsste das Programm erweitert werden, wenn auch die Faktultät (!) unterstützt werden soll?


Das angehängte Projekt beinhaltet meine Lösung für die erweiterte Aufgabenstellung

# Mermaid UML


```mermaid
classDiagram
%% ===========================
%% ========= AST =============
%% ===========================

    %% Base Node
    class Node {
        <<abstract>>
        +Evaluate(history)
        +IsNumber() bool
        +IsOperator() bool
        +ToString() wstring
    }

    class NumberNode {
        -double m_value
        +Evaluate(history)
        +GetValue() double
    }

    class OperatorNode {
        -wchar_t m_symbol
        -Node* m_left
        -Node* m_right
        +Evaluate(history)
        +GetOperator()
        +GetLeft()
        +GetRight()
    }

    class EvaluationHistory {
        -vector<wstring> m_entries
        +AddEntryToHistory(entry)
        +GetEntries()
    }

    class Result {
        -double m_value
        -EvaluationHistory m_history
        +GetValue()
        +GetHistory()
        +FormatScientific(value)
    }

    class MathEngine {
        +Evaluate(root, withHistory) Result
    }

    class Visualizer {
        +ToAsciiTree(root) wstring
        +DisplayAst(root)
    }

    Node <|-- NumberNode
    Node <|-- OperatorNode
    OperatorNode --> Node : left/right
    NumberNode --> Node
    MathEngine --> Node
    MathEngine --> Result
    Result --> EvaluationHistory
    Node --> EvaluationHistory : Evaluate()

%% ===========================
%% ======== PARSER ===========
%% ===========================

    class Token {
        +TokenType m_type
        +wstring m_value
    }

    class TokenType {
        <<enumeration>>
        Number
        UnaryOperator
        BinaryOperator
        LeftParen
        RightParen
        PostfixOperator
        EndOfFile
    }

    class Tokenizer {
        +Tokenize(input) vector<Token>
        -ParseNumber()
        -IsDigit()
        -IsOperator()
    }

    class Parser {
        -vector<Token> m_tokens
        -size_t m_position
        +Parse(tokens) Node*
        -ParseExpression()
        -ParseTerm()
        -ParseExponent()
        -ParseFactor()
        -ParseFakultaet()
    }

    class NodeFactory {
        +CreateNumber(value) Node*
        +CreateOperator(symbol,left,right) Node*
    }

    Tokenizer --> Token
    Parser --> Token
    Parser --> NodeFactory
    Parser --> Node

%% ===========================
%% ======== MANAGER ==========
%% ===========================

    class CalculationResult {
        +bool ok
        +wstring errorMessage
        +Result result
        +Node* root
    }

    class CalculatorAPI {
        +ProcessInput(str) CalculationResult
        +NarrowToWide(str)
    }

    class InputManager {
        +GetInput() wstring
    }

    class OutputManager {
        +DisplayResult(result)
        +DisplayHistory(history)
        +FormatResult(result) wstring
    }

    CalculatorAPI --> Tokenizer
    CalculatorAPI --> Parser
    CalculatorAPI --> MathEngine
    CalculatorAPI --> CalculationResult
    CalculatorAPI --> Node
    OutputManager --> Result
    OutputManager --> EvaluationHistory

%% ===========================
%% ======== EXCEPTION ========
%% ===========================

    class wexception {
        -wstring wmsg
        -string utf8msg
        +wwhat()
        +what()
    }

    class wstring_runtime_error {
        -wstring wmsg
        +wwhat()
    }

    class Exceptionhandler {
        +ProcessInput(wstring) wstring
    }

    Tokenizer --> wstring_runtime_error
    CalculatorAPI --> wexception
    Exceptionhandler --> Tokenizer
    Exceptionhandler --> Parser
    Exceptionhandler --> MathEngine
    Exceptionhandler --> OutputManager

%% ===========================
%% ========== UI =============
%% ===========================

    class UiLayout {
        +Rect inputBox
        +Rect menuRect
        +Rect historyRect
        +Rect treeRect
        +Rect solutionRect
    }

    class UiConfig {
        +UiLayout layout
        +Settings settings
    }

    class Rect {
        +x,y,width,height
    }

    class Settings {
        +borders : bool
        +textColor
        +borderColor
    }

    class UiState {
        +MenuPage currentPage
        +InputMode inputMode
        +bool running
        +SwitchInputMode()
    }

    class MenuPage {
        <<enumeration>>
        Welcome
        Calculator
        Settings
        Exit
    }

    class InputMode {
        <<enumeration>>
        MenuSelect
        EnterFormula
    }

    class DirtyFlags {
        +header
        +menu
        +history
        +tree
        +solution
        +full
        +Initialize()
        +Reset()
    }

    class UiFrameState {
        +wstring headerText
        +wstring menuText
        +wstring historyText
        +wstring treeText
        +wstring solutionText
        +DirtyFlags dirty
    }

    class InputHandler {
        +ReadKey()
        +ReadNavigationKey()
        +ReadLineBlocking()
        +NormalizeOperators(str)
    }

    class RenderManager {
        +Render(frame,dirty)
    }

    class RenderUtils {
        +DrawBorder()
        +DrawTextParser()
        +SetColor()
        +WrapText()
        +HideCursor()
    }

    class MenuRenderer {
        +BuildMenuText()
        +DrawMenuList()
    }

    class MenuManager {
        +HandleMenuPage(state,frame,dirty)
        +HandleCalculatorPage(state,frame,dirty)
        +HandleSettingsPage(state,frame,dirty)
    }

    class Menu {
        +MenuMain()
    }

    %% UI Bezüge
    Menu --> MenuManager
    Menu --> RenderManager
    Menu --> UiState
    MenuManager --> UiFrameState
    MenuManager --> DirtyFlags
    MenuManager --> CalculatorAPI
    MenuManager --> Visualizer
    MenuManager --> InputHandler

    RenderManager --> UiConfig
    RenderManager --> UiFrameState
    RenderManager --> DirtyFlags
    RenderManager --> RenderUtils

    InputHandler --> UiState
```


# Code Erklärung
## 1. Gesamtüberblick des Projekts

Das Projekt ist ein **wissenschaftlicher Konsolen-Taschenrechner für Windows**, der:

- mathematische Ausdrücke als **Text** entgegennimmt (inkl. `+ - * / ÷ × ^ % !` sowie Klammern und Vorzeichen),
    
- daraus einen **Abstract Syntax Tree (AST)** aufbaut,
    
- diesen AST über eine **MathEngine** auswertet und
    
- das Ergebnis plus **Berechnungsverlauf** (EvaluationHistory) und einen **farbigen ASCII-Baum** des AST anzeigt,
    
- eingebettet in ein **fensterbasiertes Konsolen-UI** (Rahmen, Menü, History-Box, Baum-Box, Solution-Box).
    

Die Schichten grob:

- **AST**: `Node`, `NumberNode`, `OperatorNode`, `Result`, `EvaluationHistory`, `MathEngine`, `Visualizer`
    
- **Parser**: `TokenType`, `Token`, `Tokenizer`, `NodeFactory`, `Parser`
    
- **Exceptionhandling**: `wexception`, `wstring_runtime_error`, `Exceptionhandler`
    
- **Manager/API**: `InputManager`, `OutputManager`, `CalculatorAPI`
    
- **UI-Schicht**: Konfiguration (`UiConfig`, `UiLayout`, `Theme`), Typen (`Rect`, `Settings`, `UiState`, `UiFrameState`, `DirtyFlags`, `Menu`), Input/Render (`InputHandler`, `RenderManager`, `RenderUtils`, `MenuRenderer`)
    
- **Einstiegspunkt**: `main()` ruft `Menu::MenuMain()`
    

---

## 2. Laufzeit-Ablauf (vom `main()` bis zur Berechnung)

### 2.1 Einstieg

`main()` ist sehr schlank:

- Erzeugt ein `Messerli::UI::Types::Menu`-Objekt.
    
- Ruft `menu.MenuMain();`.
    

```cpp
int main()
{
    Messerli::UI::Types::Menu menu;
    menu.MenuMain();
    return 0;
}
```

### 2.2 Hauptmenü-Loop

`Menu::MenuMain()` initialisiert:

- ein `UiFrameState frame` (alle Texte und Listen für UI),
    
- ein `DirtyFlags dirty` (welche Teile müssen neu gezeichnet werden?),
    
- `UiState state` (aktuelle Seite, InputMode, running-Flag).
    

Es setzt:

- `frame.menuSelection = 0;`
    
- ruft `MenuRenderer::BuildMenuText` um das Menü als Text zu generieren,
    
- markiert alle Bereiche als `dirty` (header, menu, history, solution, tree).
    

Dann Hauptloop:

```cpp
while (state.running) {
    switch (state.currentPage) {
        case MenuPage::Welcome:
            menuManager.HandleMenuPage(state, frame, dirty);
            break;
        case MenuPage::Calculator:
            menuManager.HandleCalculatorPage(state, frame, dirty);
            break;
        case MenuPage::Settings:
            menuManager.HandleSettingsPage(state, frame, dirty);
            break;
        ...
    }

    renderer.Render(frame, dirty);
    dirty = {};
    Sleep(25);
}
```

- Je nach `currentPage` wird die entsprechende Handler-Methode im `MenuManager` aufgerufen.
    
- Anschließend rendert `RenderManager::Render` nur die Bereiche, deren DirtyFlag gesetzt ist, und setzt dann `dirty` zurück.
    

---

## 3. UI-Schicht im Detail

### 3.1 Layout und Config

`UiLayout` definiert feste Rechtecke (Koordinaten + Breite/Höhe) für:

- `inputBox` (Header/Eingabetext),
    
- `menuRect` (linkes Menü),
    
- `historyRect` (Rechenweg),
    
- `treeRect` (AST-Baum),
    
- `solutionRect` (Ergebnis-Box).
    

```cpp
UiLayout::UiLayout() :
    inputBox(31, 2, 81, 5),
    menuRect(2, 2, 30, 20),
    historyRect(31, 6, 81, 20),
    treeRect(2, 25, 110, 30),
    solutionRect(2, 21, 30, 5)
{}
```

`UiConfig` bündelt ein `UiLayout` und `Settings`.

`Settings` enthält aktuell nur:

- `bool borders = true;`
    
- `std::wstring textColor;`
    
- `std::wstring borderColor;`
    

`Theme` definiert drei RGB-Farben (`borderColor`, `textColor`, `highlightColor`) als `Color`, ist aber noch von der restlichen Rendering-Logik weitgehend entkoppelt (UI nutzt derzeit überwiegend `SetConsoleTextAttribute`).

### 3.2 UI-State-Typen

- `UiState`:
    
    - `MenuPage currentPage` (Welcome, Calculator, Settings, Exit)
        
    - `InputMode inputMode` (MenuSelect / EnterFormula)
        
    - `bool running` (Hauptloop)
        
    - `SwitchInputMode()` toggelt zwischen MenuSelect und EnterFormula.
        
- `UiFrameState`:
    
    - enthält alle **anzeigerelevanten Strings**: `headerText`, `menuText`, `historyText`, `treeText`, `solutionText`.
        
    - zusätzlich Rohdatenlisten: `history`, `menuItems`, `historyLines`, `treeLines`, `solutionLines`.
        
    - eine Kopie von `Settings` und `DirtyFlags`.
        
- `DirtyFlags`:
    
    - Booleans pro Bereich (`header`, `menu`, `history`, `tree`, `solution`, `full`).
        
    - `Initialize()` setzt alles auf dirty beim Start.
        
    - `AnyDirty()` checkt, ob irgendwo ein Redraw nötig ist.
        

### 3.3 InputHandler (Tastatur-Einlesen)

`InputHandler` ist **Windows-spezifisch**, verwendet `conio.h`, `_getch`, `GetAsyncKeyState`, `FlushConsoleInputBuffer`, `_setmode`, `GetStdHandle`.

- `ReadKey()`:
    
    - Prüft `_kbhit()`; falls kein Key, `Key::None`.
        
    - Liest `c = _getch()` und mappt auf eigene Key-Enum (`Up`, `Down`, `Left`, `Right`, `Enter`, `Escape`), kombiniert mit `GetAsyncKeyState` der Windows-VK-Konstanten.
        
- `ReadNavigationKey()`:
    
    - blockiert, bis ein Key ungleich `None` kommt (mit Sleep(5) Polling).
        
- `ReadLineBlocking()`:
    
    - leert den Input-Buffer (`FlushConsoleInputBuffer`),
        
    - setzt stdin/stdout auf Wide-Mode (`_O_WTEXT`),
        
    - liest eine `std::wstring` via `std::getline(std::wcin, line)`.
        
- `NormalizeOperators()`:
    
    - ersetzt `×` → `*`, `÷` → `/`, `,` → `.`
        
    - sorgt dafür, dass UI-Eingaben mit typischen Unicode-Zeichen in die reine Parser-Syntax überführt werden.
        

### 3.4 RenderManager & RenderUtils

`RenderManager` nutzt `RenderUtils`, um Rahmen und Text in die Rechtecke zu zeichnen.

- Konstruktor ruft `RenderUtils::EnableUtf8` → `SetConsoleOutputCP(CP_UTF8)` und `SetConsoleCP(CP_UTF8)`.
    
- `Render(frame, dirty)`:
    
    - Für jeden Bereich, dessen Flag in `dirty` gesetzt ist:
        
        - `SetColor(fg,bg)` (z.B. `(2,0)` für grün, `(4,0)` für blau beim Tree),
            
        - `DrawBorder(rect, settings)` zeichnet ASCII-Rahmen mit `*`,
            
        - `DrawTextParser(rect, text)` zeichnet den Inhalt (Zeilenumbrüche auswertend) ins Innere der Box.
            
- Die privaten Methoden `RenderInputBox`, `RenderMenuBox`, `RenderHistoryBox`, `RenderTreeBox`, `RenderSolutionBox` sind alternative Renderwege, die Listen-basierte Darstellung verwenden (für Scrollen etc.), aktuell aber im Hauptpfad nicht verwendet.
    

`RenderUtils`:

- `SetColor/ResetColor` → `SetConsoleTextAttribute` für FG/BG.
    
- `HideCursor/ShowCursor` → `GetConsoleCursorInfo`, `SetConsoleCursorInfo`.
    
- `EnableUtf8` → CP UTF-8.
    
- `DrawBorder` → einfacher Rechteckrahmen mit `*`.
    
- `DrawTextParser` → cursor-basierte Ausgabe einer wstring ins Rechteck (beachtet `\n`).
    
- `WrapText` → bricht Text auf bestimmter Spaltenbreite um.
    

`MenuRenderer` stellt eine alternative Menüdarstellung bereit:

- `BuildMenuText` erzeugt `frame.menuText` mit `"> "` vor dem selektierten Eintrag.
    
- `DrawMenuList` rendert direkt per Cursor-Positionierung und `SetConsoleTextAttribute`. Wird im früheren, auskommentierten Main verwendet, aktuell nutzt Menu/RenderManager nur `BuildMenuText` und `DrawTextParser`.
    

### 3.5 MenuManager – UI-Logik

`MenuManager` kapselt die Logik für:

- **Welcome/Startmenü** (`HandleMenuPage`)
    
- **Calculator-Seite** (`HandleCalculatorPage`)
    
- **Settings-Seite** (`HandleSettingsPage`)
    

#### Welcome/Startmenü

- Liest `Key key = InputHandler::ReadKey();`.
    
- Oben/untenscrollen im Menü: Anpassung von `frame.menuSelection`, dann `BuildMenuText(frame)` und `dirty.menu = true`.
    
- Bei Enter:
    
    - Index `0` → `state.currentPage = MenuPage::Calculator; dirty.header = true;`
        
    - Index `1` → `Settings`
        
    - Index `2` → `state.running = false` → loop endet.
        

#### Calculator-Seite

Zweiphasig, gesteuert durch `state.inputMode`:

1. **Erster Eintritt:**
    
    - Wenn `inputMode == MenuSelect`:
        
        - Setzt `state.inputMode = EnterFormula`;
            
        - `frame.headerText = L"Bitte Formel eingeben:"; dirty.header = true;`
            
        - Falls `Escape`: zurück zur Welcome-Seite.
            
    - Noch kein Lesen der Formel, nur UI-Statuswechsel.
        
2. **Formeleingabe:**
    
    - `std::wstring formula = InputHandler::ReadLineBlocking();`
        
    - `frame.inputText = formula;`
        
    - `state.inputMode = MenuSelect;` (zurück ins selektierbare Menüverhalten)
        
    - Aufruf der Rechenlogik:
        
        ```cpp
        auto calc = Tools::Manager::CalculatorAPI::ProcessInput(formula);
        ```
        
    - Fehlerfall (`!calc.ok`):
        
        - `frame.historyText = L"Fehler: " + calc.errorMessage;`
            
        - `frame.solutionText = L"Result: n/a";`
            
        - `dirty.history = dirty.solution = true;`
            
    - Erfolgsfall:
        
        - History aus `Result` in `frame.historyText` schreiben (jede History-Zeile in `std::wstringstream`).
            
        - Wert:
            
            - Falls `value > 2.0e18`: Formatierung via `Result::FormatScientific(value)`, sonst `std::to_wstring(value)`.
                
            - in `frame.solutionText` als `"Result: ..."` ablegen.
                
        - AST-Baum:
            
            - `Visualizer::ToAsciiTree(calc.root)` erzeugt eine farbige Baumdarstellung als wstring.
                
            - `WrapText(rawTree, treeWidth - 2)` bricht sie passend für die `treeRect`-Breite um.
                
            - `frame.treeText = ...; dirty.tree = true;`
                
            - `delete calc.root;` (Freigabe des AST-Baums).
                

`HandleSettingsPage` zeigt aktuell nur statischen Text und reagiert auf `Escape` zurück zur Welcome-Seite.

---

## 4. Parser-Schicht

### 4.1 Token und TokenType

`enum class TokenType` kennt:

- `Number`, `BinaryOperator`, `UnaryOperator`, `LeftParen`, `RightParen`, `EndOfFile`, `PostfixOperator`.
    

`Token` speichert:

- `TokenType m_type;`
    
- `std::wstring m_value;` (z.B. `"123.45"`, `"+"`, `"("`, `"!"`).
    

### 4.2 Tokenizer – Lexikalische Analyse

`Tokenizer::Tokenize(const std::wstring& input)` läuft Zeichen für Zeichen und erzeugt Tokens.

Wichtige Regeln:

- **Whitespace** wird ignoriert.
    
- **Zahlen**: über `ParseNumber`:
    
    - liest Ziffern und höchstens einen Dezimalpunkt `.`;
        
    - gibt `Token(TokenType::Number, numberString)` zurück.
        
- **Klammern**:
    
    - `(` → `LeftParen`.
        
    - `)` → `RightParen`, danach wird auf implizite Multiplikation geprüft:
        
        - Wenn direkt hinter `)` eine Ziffer oder `(` kommt, wird automatisch ein `BinaryOperator "*"`` eingefügt (entspricht` )(`→`)*(`oder`)2`→`)*2`).
            
- **Operatoren**:
    
    - `IsOperator` erkennt `+ - × ∗ ∙ * ÷ : / ^ % !`.
        
    - Entscheidung **unär vs. binär** (für `+` und `-`):
        
        - Schaut auf letztes Token:
            
            - Gibt es kein letztes Token oder das letzte ist _kein_ abgeschlossenes Primär-Ausdrucksende (Zahl, `RightParen`, `PostfixOperator`), dann wird `+/-` als `UnaryOperator` klassifiziert (z.B. Start von `-3`, `(-5)`, `2* -3`).
                
            - Sonst als `BinaryOperator`.
                
    - Postfixoperator `!`:
        
        - Nur erlaubt, wenn vorher ein „Primär-Ende“ war (Zahl, `)`, `postfix`).
            
        - Sonst wirft Tokenizer eine `wstring_runtime_error("Unexpected postfix '!' ...")`.
            
    - Andere Operatoren (`*`, `/`, `÷`, `×`, `∗`, `∙`, `:`, `^`, `%`) immer BinaryOperator.
        

Unbekannte Zeichen lösen `wstring_runtime_error` mit Fehlermeldung aus, die später bis zur UI hochgereicht wird.

### 4.3 NodeFactory – AST-Node-Erzeugung

- `CreateNumber(const std::wstring&)` → `std::stod` → `new NumberNode(double)`.
    
- `CreateOperator(wchar_t symbol, Node* left, Node* right)` → `new OperatorNode(symbol, left, right)`.
    

### 4.4 Parser – Rekursiver Abstieg

`Parser::Parse(const std::vector<Token>& tokens)`:

- speichert Tokens intern, setzt `m_position = 0`;
    
- ruft `ParseExpression()` und erwartet danach `IsAtEnd() == true`, sonst Fehler „Unexpected token after parsing complete expression“.
    

Grammatik (vereinfacht):

- **Expression**: Term { (`+`|`-`) Term }
    
- **Term**: Exponent { (`*`|`/`|`÷`|`×`|`∗`|`∙`|`%`) Exponent }
    
- **Exponent**: Factor { `^` Exponent } (also rechtsassoziativ)
    
- **Factor**:
    
    - Zahl
        
    - `(` Expression `)`
        
    - unärer `+` oder `-` vor Factor
        
- **Postfix**: zero-or-more `!` hinter einem Factor
    

Implementiert via:

- `ParseExpression()`:
    
    - `left = ParseTerm();`
        
    - while current token binärer `+` oder `-` → neuen OperatorNode mit `left` und neuem `right = ParseTerm()` erstellen; `left` ersetzen.
        
- `ParseTerm()`:
    
    - `left = ParseExponent();`
        
    - while current token binärer `* / ÷ × ∗ ∙ %` → analog zu oben.
        
- `ParseExponent()`:
    
    - `left = ParseFactor();`
        
    - while current token binärer `^`:
        
        - `right = ParseExponent()` (rekursiv: **rechtsassoziativ**),
            
        - `left = CreateOperator('^', left, right);`
            
- `ParseFactor()`:
    
    - Zahl → `CreateNumber`, `Advance()`.
        
    - `(` → Expression → erwartet `RightParen`, sonst Fehler „Missing closing parenthesis ')'“.
        
    - Unärer `+`:
        
        - ignoriert: `node = inner;`.
            
    - Unärer `-`:
        
        - wird als `0 - inner` umgesetzt (`CreateNumber("0")` und `CreateOperator('-', zero, inner)`).
            
    - Sonst `runtime_error("Unexpected token in factor")`.
        
- `ParseFakultaet(AST::Node* node)`:
    
    - hängt beliebig viele `!` als Postfix an: aus `x!!` wird z.B. `Operator('!', Operator('!', x, nullptr), nullptr)`.
        

---

## 5. AST-Schicht & MathEngine

### 5.1 Basis: Node

`Node` ist abstrakt und definiert:

- `virtual double Evaluate(EvaluationHistory& history) = 0;`
    
- `virtual bool IsNumber() const;` (default false)
    
- `virtual bool IsOperator() const;` (default false)
    
- `virtual std::wstring ToString() const = 0;`
    

### 5.2 NumberNode

- hält `double m_value`.
    
- `Evaluate`:
    
    - loggt: `"Number: <Wert>"` in `EvaluationHistory`,
        
    - gibt `m_value` zurück.
        

### 5.3 OperatorNode

- hält:
    
    - `wchar_t m_symbol;`
        
    - `Node* m_left;`
        
    - `Node* m_right;` (bei `!` = nullptr).
        

`Evaluate`:

1. Wert der Kinder holen:
    
    - `leftValue = m_left ? m_left->Evaluate(history) : 0.0;`
        
    - `rightValue = m_right ? m_right->Evaluate(history) : 0.0;`
        
2. Operator switch:
    
    - `+`, `-`, `*` und diverse Unicode-Multiplikatoren (`×`, `∗`, `∙`) → klassisch.
        
    - `/`, `:`, `÷`: Division, bei `rightValue == 0.0` → `runtime_error("Division by zero")`.
        
    - `^`: `std::pow(leftValue, rightValue)`.
        
    - `%`: cast auf int (`trunc`), `%` mit Check auf `b == 0`.
        
    - `!`:
        
        - `m_right` muss `nullptr` sein, sonst interner Fehler.
            
        - `n = leftValue` als `long double`:
            
            - `n > 170` → `+inf` (double Overflow-Schutz).
                
            - `n < 0` → Fehler („Factorial undefined for negative values“).
                
            - `n <= 20`: exakte Schleifenberechnung.
                
            - sonst approx über Stirling (`ln_fact = 0.5 ln(2πn) + n(ln n - 1)` → `exp(ln_fact)`).
                
3. Pro Operation wird eine History-Zeile wie  
    `"Evaluated: <left> <symbol> <right> = <result>"`  
    in `history` angehängt.
    

### 5.4 EvaluationHistory

Sehr simpel: nur `std::vector<std::wstring> m_entries;` mit `AddEntryToHistory` und `GetEntries()`.

### 5.5 Result

`Result` ist ein Container für:

- `double m_value`,
    
- `EvaluationHistory m_history`.
    

Es bietet:

- Getter/Setter für Value/History,
    
- statische Formatierungsfunktion `FormatScientific(double)`:
    
    - Behandelt `NaN` / `±Infinity` explizit.
        
    - Für |value| ≥ 1e6 oder zwischen (0, 1e-4) → wissenschaftliche Darstellung mit `std::scientific` und 12 Stellen.
        
        - Trailing zeros vor dem `e` werden entfernt, ebenso ein `.` direkt vor `e`.
            
    - Sonst fixed mit 12 Stellen, trailing zeros und evtl. das trailing `.` werden gekürzt.
        

### 5.6 MathEngine

`MathEngine::Evaluate(Node* root, bool withHistory)`:

- Erzeugt ein lokales `Result result;`.
    
- Wenn `withHistory`:
    
    - erzeugt `EvaluationHistory history;` und ruft `root->Evaluate(history)`, speichert Wert + History im Result.
        
- Sonst evaluiert mit Dummy-History.
    

---

## 6. Exception-Schicht

### 6.1 wexception

- erbt von `std::exception`.
    
- annimmt `std::wstring msg`, speichert `wmsg` und wandelt für `what()` in UTF-8 um (eigenes `utf16_to_utf8`).
    

### 6.2 wstring_runtime_error

- erbt von `std::runtime_error` und nimmt `std::wstring`, die in UTF-8 enkodiert wird (ähnliche Logik).
    
- bietet `wwhat()` → `const std::wstring&`.
    

Diese Klasse wird im `Tokenizer` für Tokenizer-Fehler verwendet (z. B. unerwartetes `!` oder unbekanntes Zeichen).

### 6.3 Exceptionhandler

`Exceptionhandler::ProcessInput(const std::wstring& input)`:

- Tokenize → Parse → Evaluate → FormatResult.
    
- Bei `std::exception` wird `ex.what()` als Narrow-String in wstring kopiert → `"Fehler: <message>"`.
    
- Bei unbekanntem Fehler → `"Fehler: Unbekannter Fehler."`.
    

_Hinweis:_ Diese Funktion verwendet direkt Parser/Tokenizer/MathEngine/OutputManager, ohne den `CalculatorAPI`. Sie scheint ein älteres, nicht UI-gekoppeltes Interface zu sein – und sie **löscht den AST nicht**, also potenzieller Memory Leak.

---

## 7. Manager / API-Schicht

### 7.1 InputManager

- `GetInput()` liest eine wstring aus `std::wcin` mit Prompt „Enter your Mathproblem: “ – ein älteres, nicht UI-gebundenes Interface. Wenn Später in MFC angebunden, kann es nochmals verwendet werden. 
    

### 7.2 OutputManager

- `DisplayResult` / `DisplayHistory` schreiben `wstrings` per `std::wcout`.
    
- `FormatResult`:
    
    - Wenn `result.GetValue() > 2` → `Result::FormatScientific(value)`,
        
    - sonst einfache `std::to_wstring`.
        
- `FormatHistory` iteriert über `EvaluationHistory` und baut eine große wstring mit `\n`.
    

Wird noch in `Exceptionhandler` verwendet, im UI-Weg aber nicht mehr direkt.

### 7.3 CalculatorAPI

`CalculationResult`:

- Flag `ok`,
    
- `std::wstring errorMessage`,
    
- `Tools::AST::Result result`,
    
- `Tools::AST::Node* root` (zurückgegeben an UI für AST-Anzeige).
    

`CalculatorAPI::ProcessInput(const std::wstring& rawInput)`:

1. Normalisiert Operatoren: `UI::InputHandler::NormalizeOperators(rawInput)`.
    
2. Tokenization, Parsing: `Tokenizer` → `Parser`.
    
3. Evaluation: `MathEngine::Evaluate(root, true)`.
    
4. Bei Erfolg:
    
    - setzt `out.ok = true; out.result = std::move(result); out.root = root;`
        
    - gibt `out` zurück, ohne root zu deleteten.
        
5. Bei Fehlern:
    
    - `catch (wexception)` → `errorMessage = ex.wwhat();`
        
    - `catch (std::exception)` → `errorMessage = NarrowToWide(ex.what());`
        
    - generische `catch (...)` → `"Unbekannter Fehler."`
        
    - wenn `root` gesetzt ist, wird es gelöscht und `out.root = nullptr;`.
        

Aufrufer (UI) ist damit verantwortlich, `root` zu löschen, wenn `ok == true`. Das macht `MenuManager::HandleCalculatorPage`.

---

## 8. Visualisierung des AST

Die Klasse `Visualizer` bietet:

- `DisplayAst(const Node* root)` → direkte Ausgabe in `std::wcout` als einfache Baumstruktur (wird im Parser aktuell nur in Kommentaren verwendet).
    
- `ToAsciiTree(const Node* root)` → gibt eine farbcodierte ASCII-Baumdarstellung als wstring zurück.
    
    - Intern nutzt `BuildAscii`, die rekursiv:
        
        - Farbstufen nach Tiefe (`Color::Blue0/1/2`) verwendet,
            
        - Zahlen in Grau, Operatoren in farbig (`+` grün, `-` hellgrün, `*` rot, `/` hellrot),
            
        - Präfixe/Connectoren für Baumstruktur aufbaut, inklusive einigen Zeilenumbrüchen und VT-Color-Codes.
            

`MenuManager::HandleCalculatorPage` verwendet `ToAsciiTree` und wrapped den Text mit `RenderUtils::WrapText`, bevor er im `treeRect` angezeigt wird.

---

## 9. Architektur-Bewertung & Verbesserungsansätze

### 9.1 Stärken

- **Schichtentrennung** ist klar:
    
    - AST ↔ Parser ↔ MathEngine ↔ API/Manager ↔ UI.
        
- Parser ist ein gut lesbarer rekursiver Abstieg mit korrekter Präzedenz (inkl. rechtsassoziativem `^`).
    
- Unterstützung von:
    
    - unären Operatoren,
        
    - `!` als Postfix mit Mehrfachauflösung,
        
    - impliziter Multiplikation nach `)` und vor `(` oder Zahl.
        
- History-Tracking und visualisierte AST-Struktur sind didaktisch sehr wertvoll.
    

### 9.2 Memory-Management

- AST-Nodes werden per `new` erzeugt und manuell gelöscht:
    
    - Im `CalculatorAPI`-Pfad korrekt: Root wird nur bei Fehlern gelöscht; bei Erfolg gibt API die Ownership an UI, das nach Verwendung `delete root;` aufruft.
        
    - Im `Exceptionhandler`-Pfad wird `ast` nicht freigegeben → Memory Leak.
        

**Empfehlung:**

- AST-Nodes konsequent per `std::unique_ptr<Node>` verwalten.
    
    - NodeFactory gibt `std::unique_ptr<Node>` zurück.
        
    - Parser speichert und verschiebt `unique_ptr`.
        
    - MathEngine nimmt `Node&` / `Node*` ohne Ownership oder `const Node&`.
        
- CalculationResult könnte `std::unique_ptr<Node>` für `root` verwenden; so entfällt manuelles `delete`.
    

### 9.3 Exceptions & Fehlermeldungen

- Gute Verwendung von eigenen wstring-Exceptions, plus Fallback auf `std::exception`.
    
- Teilweise doppelte Pfade (`Exceptionhandler` vs. `CalculatorAPI`):
    
    - Langfristig wäre es sauberer, nur **eine** zentrale API zu haben (CalculatorAPI) und `Exceptionhandler` ggf. darauf aufzubauen oder entfernen.
        

### 9.4 UI-Entkopplung & Testbarkeit

- UI und Logik sind gut getrennt: der gesamte Parser/Engine-Teil ist UI-agnostisch.
    
- `InputHandler` und `RenderUtils` sind Windows-spezifisch und nutzen globale State (Konsole) → für Tests schwer simulierbar.
    

Verbesserungen:

- Abstrakte IO-Interfaces (z.B. `IInput`, `IRenderer`), die in Tests gemockt werden können.
    
- Windows-Spezifika in eigene „Platform“-Schicht kapseln.
    

### 9.5 Sonstige Punkte / Refactoring-Ideen


        
- `Theme` & `Settings` vs. `SetConsoleTextAttribute`:
    
    - Derzeit wird `Theme` kaum verwendet; eine künftige Refactor-Stufe könnte alle Farbangaben durch Theme/Settings laufen lassen, sodass du z.B. zwischen C64-Theme, DOS-Theme etc. umschalten kannst (die alten Kommentarbeispiele deuten das an).
        

