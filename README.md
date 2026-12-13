<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0f172a,50:1d4ed8,100:06b6d4&height=160&section=header&text=Tic-Tac-Toe%20(X-O)%20%E2%80%A2%20C%2B%2B17&fontSize=34&fontColor=ffffff&animation=twinkling" alt="Tic-Tac-Toe C++17 Banner" />

<a href="https://git.io/typing-svg">
  <img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=20&pause=1200&color=22D3EE&center=true&vCenter=true&width=640&lines=Console+X-O+Game+in+Modern+C%2B%2B17;Strategy+Pattern+%7C+Minimax+AI+%7C+Unit+Tests;PvP+%26+PvE+Modes+with+Score+Tracking" alt="Typing SVG" />
</a>

<br />

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Architecture](https://img.shields.io/badge/Design-OOP%20%2B%20Strategy-0EA5E9?style=for-the-badge)
![AI](https://img.shields.io/badge/AI-Minimax%20Search-10B981?style=for-the-badge)
![Tests](https://img.shields.io/badge/Tests-Built--in%20%28--test%29-F59E0B?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-CLI%20%2F%20Terminal-6366F1?style=for-the-badge)

</div>

---

> [!NOTE]
> **نظرة سريعة على المشروع:** لعبة **Tic-Tac-Toe (X-O)** مبنية بلغة **C++17** للعمل على الطرفية (Console)، وتعتمد على مبادئ البرمجة كائنية التوجه (**OOP**) ونمط التصميم **Strategy** لفصل منطق اللوحة (`Board`) عن اللاعبين (`Player`) وذكاء الكمبيوتر (`Strategy`)، مع مجموعة اختبارات آلية مدمجة عبر العلم `--test`.

---

## فريق العمل (Team Members)

- **1. محمود رأفت محمد**
- **2. محمد خالد عمر عبده**
- **3. ابراهيم احمد محمد**
- **4. فارس سامح سيف**
- **5. رضوى جابر حكيرش**
- **6. عبدالله مصطفى عبدالمجيد**

---

## أبرز المميزات

* **أوضاع لعب متعددة:** لاعب ضد لاعب (**Player vs Player**) أو لاعب ضد الكمبيوتر (**Player vs Computer**).
* **تحكم كامل في بداية الجولة:** اختيار رمز البداية (`X` أو `O`) وتحديد من يبدأ اللعب أولاً.
* **3 مستويات صعوبة للكمبيوتر:**
  * **Easy (`RandomStrategy`):** يختار خانة متاحة عشوائياً.
  * **Medium (`BlockWinStrategy`):** يبحث عن ضربة فوز فورية أولاً، ثم يسد تهديد الخصم المباشر، وإلا يعود للاختيار العشوائي.
  * **Hard (`MinimaxStrategy`):** يستكشف شجرة الحالات باستخدام خوارزمية **Minimax** مع خصم العمق (`10 - depth` / `depth - 10`) لتفضيل الفوز الأسرع وتأخير الخسارة.
* **تتبع النتائج:** حفظ عداد الانتصارات والتعادلات بين الجولات مع إمكانية بدء جولة جديدة، تصفير النقاط، أو الخروج.
* **إدخال آمن واختبارات مدمجة:** معالجة الإدخالات غير الصالحة و`EOF`، بالإضافة إلى وضع `--test` للتحقق التلقائي من قواعد اللعبة والذكاء الاصطناعي.

---

## البنية المعمارية ومخطط الفئات (Architecture)

```mermaid
classDiagram
    class Game {
        -Board board
        -unique_ptr~Player~ players[2]
        -string names[2]
        -int scores[2]
        -int draws
        +run()
        -setup()
        -playRound()
        -printScore()
    }

    class Board {
        -char cells[9]
        +reset()
        +isEmpty(int p) bool
        +place(int p, char mark) bool
        +winner() char
        +isFull() bool
        +emptyCells() vector~int~
        +print()
    }

    class Player {
        <<abstract>>
        #char symbol
        +getSymbol() char
        +chooseMove(const Board& b) int*
    }

    class HumanPlayer {
        +chooseMove(const Board& b) int
    }

    class ComputerPlayer {
        -unique_ptr~Strategy~ strategy
        +chooseMove(const Board& b) int
    }

    class Strategy {
        <<abstract>>
        +pickMove(const Board& b, char me) int*
    }

    class RandomStrategy {
        +pickMove(const Board& b, char) int
    }

    class BlockWinStrategy {
        -RandomStrategy fallback
        +pickMove(const Board& b, char me) int
    }

    class MinimaxStrategy {
        +pickMove(const Board& b, char me) int
        -minimax(...) int
    }

    Game --> Board : يدير
    Game --> Player : يضم لاعبين [0..1]
    Player <|-- HumanPlayer
    Player <|-- ComputerPlayer
    ComputerPlayer --> Strategy : يستخدم استراتيجية
    Strategy <|-- RandomStrategy
    Strategy <|-- BlockWinStrategy
    Strategy <|-- MinimaxStrategy
    BlockWinStrategy --> RandomStrategy : fallback
