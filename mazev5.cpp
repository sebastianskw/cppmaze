#include <iostream>
#include <vector>
#include <stdexcept>
#include <string>
#include <array>
#include <sstream>
#include <typeinfo>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <variant>
#include <cstdlib>
#include <random>
#include <map>
#include <limits>
#include <functional>
#define NOMINMAX
#include <windows.h>
#include <algorithm>
using std::array;
using std::cin;
using std::cout;
using std::endl;
using std::string;
using std::to_string;
using std::vector;
using namespace std::chrono;
typedef vector<const std::type_info *> ClassVector;

bool check(const std::type_info *c, ClassVector &classes)
{
    for (auto p : classes)
    {
        if (p == c)
            return true;
    }
    return false;
}

string wsWrap(string text, int padding = 1)
{
    string ws(padding, ' ');
    return ws + text + ws;
}

void clearScreen()
{
    cout << "\033[H\033[J" << endl;
    cout << "";
}

vector<int> range(int times, int index = 0, char mode = 'f')
{
    vector<int> cont;
    cont.reserve(times); // save space for <times> elements of type int
    if (mode == 'f')
    {
        for (int i = 0 + index; i < times + index; i++)
        {
            cont.push_back(i);
        }
    }
    else if (mode == 'r')
    {
        for (int i = times + index - 1; i >= index; i--)
        {
            cont.push_back(i);
        }
    }
    else
    {
        throw std::invalid_argument("invalid mode");
    }
    return cont;
}

namespace colors
{
    const string COLOR_RESET = "\033[0m";

    bool checkCode(std::array<int, 3> code)
    {
        for (int i = 0; i < 3; i++)
        {
            if (code[i] < 0 || code[i] > 255)
            {
                cout << "invalid code: (" << code[0] << ", " << code[1] << ", " << code[2] << ")" << endl;
                return false;
            }
        }
        return true;
    }

    // string pSetColorRGB(std::array<int, 3> foreground, std::variant<std::array<int, 3>, bool> background = false) {
    //     string* fgValues = new string[3];
    //     string* bgValues = new string[3];
    //     if (std::array<int,3>* bg = std::get_if<std::array<int, 3>>(&background)) { //basically: if background is passed it returns a pointer
    //         for (int i = 0; i < 3; i++) {
    //             if (0 <= foreground[i] <= 255) {
    //                 fgValues[i] = to_string(foreground[i]);
    //                 continue;
    //             }
    //             if (0 <= (*bg)[i] <= 255) {
    //                 bgValues[i] = to_string((*bg)[i]);
    //                 continue;
    //             }
    //             return "\033[31mKYS";
    //         }
    //         string code = "\033[38;2"+
    //             fgValues[0]+";"+
    //             fgValues[1]+";"+
    //             fgValues[2]+";"+
    //             "m"+
    //             "\033[48;2"+
    //             bgValues[0]+";"+
    //             bgValues[1]+";"+
    //             bgValues[2]+";"+
    //             "m";
    //         delete[] fgValues;
    //         delete[] bgValues;
    //         return code;
    //     } else {
    //         delete[] bgValues;
    //         for (int i = 0; i < 3; i++) {
    //             if (0 <= foreground[i] <= 255) {
    //                 fgValues[i] = to_string(foreground[i]);
    //                 continue;
    //             };
    //             return "\033[31mKYS";
    //         }
    //         string code = "\033[38;2"+
    //         fgValues[0]+";"+
    //         fgValues[1]+";"+
    //         fgValues[2]+";"+
    //         "m";
    //         delete[] fgValues;
    //         return code;
    //     }
    // }

    const string RED = "\033[38;2;255;0;0m";

    string setColorFgRGB(
        array<int, 3> fg)
    {
        if (!checkCode(fg))
            return COLOR_RESET;
        std::stringstream ss;
        ss << "\033[38;2;" << fg[0] << ";" << fg[1] << ";" << fg[2] << "m";
        return ss.str();
    }

    string setColorBgRGB(
        array<int, 3> bg)
    {
        if (!checkCode(bg))
            return COLOR_RESET;
        std::stringstream ss;
        ss << "\033[48;2;" << bg[0] << ";" << bg[1] << ";" << bg[2] << "m";
        return ss.str();
    }

    string setColorRGB(
        array<int, 3> fg,
        array<int, 3> bg)
    {
        if (!checkCode(fg) || !checkCode(bg))
            return COLOR_RESET;
        std::stringstream ss;
        ss << "\033[38;2;" << fg[0] << ";" << fg[1] << ";" << fg[2] << "m"
           << "\033[48;2;" << bg[0] << ";" << bg[1] << ";" << bg[2] << "m";
        return ss.str();
    }

    string wrapText(string text, string code)
    {
        return code + text + COLOR_RESET;
    }

}
using namespace colors;

// so that the compiler knows that they do actually exist
class Player;
class Maze;
class MazeMap;
// first of the pair are top messages, second is bottom messages
class FramePrinter
{
public:
    static std::pair<std::vector<string>, std::vector<string>> buffer;

    static void clearBuffer(int which = 0)
    {
        if (which == 0)
        {
            buffer.first.clear();
            buffer.second.clear();
            return;
        }
        if (which == 1)
        {
            buffer.first.clear();
            return;
        }
        if (which == 2)
        {
            buffer.second.clear();
            return;
        }
        cout << wrapText("invalid option", setColorFgRGB({255, 0, 0})) << endl;
    }

    static void push_top(std::variant<vector<string>, string> lines)
    {
        if (std::holds_alternative<vector<string>>(lines))
        {
            for (string &line : std::get<vector<string>>(lines))
            {
                buffer.first.push_back(line);
            }
        }
        else
        {
            buffer.first.push_back(std::get<string>(lines));
        }
    }

    static void push_bottom(std::variant<vector<string>, string> lines)
    {
        if (std::holds_alternative<vector<string>>(lines))
        {
            for (string &line : std::get<vector<string>>(lines))
            {
                buffer.second.push_back(line);
            }
        }
        else
        {
            buffer.second.push_back(std::get<string>(lines));
        }
    }
    static void print(string mazeRender = "", std::pair<std::vector<string>, std::vector<string>> extraLines = {}, bool noMaze = false)
    {

        if (!noMaze && mazeRender == "")
        {
            cout << "no maze given!!!!" << endl;
            return;
        }

        clearScreen();
        for (string line : buffer.first)
        {
            cout << line << endl;
        }
        for (string line : extraLines.first)
        {
            cout << line << endl;
        }

        cout << mazeRender << endl;

        for (string line : extraLines.second)
        {
            cout << line << endl;
        }
        for (string line : buffer.second)
        {
            cout << line << endl;
        }
        FramePrinter::clearBuffer();
    }
};

std::pair<std::vector<std::string>, std::vector<std::string>> FramePrinter::buffer;
using fp = FramePrinter;
struct Coordinate
{
    int x = -1;
    int y = -1;
    Coordinate() = default;
    Coordinate(int x, int y) : x(x), y(y) {}

    string toString()
    {
        std::stringstream ss;
        ss << "x: " << x << "\n"
           << "y: " << y;
        return ss.str();
    }

    friend std::ostream &operator<<(std::ostream &s, Coordinate &c)
    {
        s << "x: " << c.x << " y: " << c.y << endl;
        return s;
    }

    friend bool operator==(const Coordinate &c1, const Coordinate &c2)
    {
        return (c1.x == c2.x && c1.y == c2.y);
    }
    friend bool operator!=(const Coordinate &c1, const Coordinate &c2)
    {
        return !(c1 == c2);
    }
    friend Coordinate operator+(const Coordinate &c1, int val)
    {
        return Coordinate(c1.x + val, c1.y + val);
    }
    friend Coordinate operator+(const Coordinate &c1, const Coordinate &c2)
    {
        return Coordinate(c1.x + c2.x, c1.y + c2.y);
    }
    // friend Coordinate operator-(const Coordinate& c1, int val) {
    //     return c1(c1.x - val, c1.y - val);
    // }
};
typedef Coordinate C;

class Field
{

protected:
    C pos;
    string symbol = "?";
    C initPos;
    Maze *currMaze;
    Field(C coords = C()) : pos(coords), initPos(pos) {}

public:
    virtual void reset()
    {
        pos = initPos;
    }

    virtual bool kills()
    {
        return false;
    }
    virtual bool isWalkable()
    {
        return false;
    }
    virtual bool isPushable()
    {
        return false;
    }
    virtual bool isDeep()
    {
        return false;
    }
    virtual bool getInto()
    {
        return true;
    }
    virtual void setMaze(Maze *maze)
    {
        this->currMaze = maze;
    }
    virtual string render()
    {
        return symbol;
    }
    C getPos()
    {
        return pos;
    }
    friend std::ostream &operator<<(std::ostream &s, Field &f)
    {
        s << f.render();
        return s;
    }
};
typedef vector<vector<Field *>> MazeVector;

class MazeMap
{
private:
    int width;
    int height;
    Maze *maze;

public:
    MazeVector map;
    MazeVector defaultMap;
    MazeMap() {}
    MazeMap(int width, int height) : width(width), height(height)
    {
        map.resize(height);
        for (int i : range(height))
        {
            map[i].resize(width);
        }
    }
    void setMaze(Maze *m)
    {
        maze = m;
    }
    int getWidth() { return width; }
    int getHeight() { return height; }
    MazeVector getMap() { return map; }
    bool withinBounds(C point)
    {
        if ((0 <= point.x && point.x < width) && (0 <= point.y && point.y < height))
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    Field *getPoint(C point)
    {
        if (withinBounds(point))
        {
            return map[point.y][point.x];
        }
        else
        {
            cout << "out of bounds" << endl;
            return nullptr;
        }
    }

    Field *setPoint(C point, Field *field)
    {
        if (withinBounds(point))
        {
            map[point.y][point.x] = field;
            if (field)
            {
                field->setMaze(this->maze);
            }
            return getPoint(point);
        }
        else
        {
            cout << wrapText("IT'S OUT OF BOUNDS YOU IDIOT", setColorFgRGB({200, 0, 0})) << endl;
            return nullptr;
        }
    }

    void fixMap()
    {
        defaultMap = map;
    }
    template <typename wall, typename empty>
    void createBorders()
    {
        cout << "BRDRS called\n";
        int counter = 1;
        for (int y = height - 1; y >= 0; y--)
        {
            for (int x = 0; x < width; x++)
            {
                if (y == 0 || y == height - 1)
                {
                    Field *p = setPoint(C(x, y), new wall());
                    continue;
                }
                if (x == 0 || x == width - 1)
                {
                    Field *p = setPoint(C(x, y), new wall());
                    continue;
                }
                Field *p = setPoint(C(x, y), new empty());
            }
        }
        // cout << ((map.size() * map[2].size() == height * width) ? "TUREE" : "FALSEE");
    }

    void drawLine(C start, C end, Field *type)
    {

        if (!(withinBounds(start) && withinBounds(end)))
        {
            cout << "uhhh not within bounds. fucking moron" << endl;
            return;
        }

        bool horizontal = start.x != end.x;
        bool vertical = start.y != end.y;
        // if (horizontal && vertical) {
        //     cout << "diagonal lines are not supported yet" << endl;
        //     return;
        // }
        C c = start;
        C i((end.x - c.x), (end.y - c.y));
        // i.x/abs(i.x) returns 1 or -1 if the number is greater or lesser than target
        C addition((i.x ? i.x / abs(i.x) : 0), (i.y ? i.y / abs(i.y) : 0));
        while (c != end)
        {
            setPoint(c, type);
            if (c.x != end.x)
            {
                c.x += addition.x;
            }
            if (c.y != end.y)
            {
                c.y += addition.y;
            }
        }
    }
    void reset()
    {
        for (auto row : map)
        {
            for (auto field : row)
            {
                if (field != nullptr)
                    field->reset();
            }
        }
    }
};

class Maze
{
private:
    C playerInitPos;

public:
    int turns;
    MazeMap map;
    Field *player;
    Maze() : turns(0) {}

    Maze &setMap(MazeMap m)
    {
        map = m;
        map.setMaze(this);
        return *this;
    }
    Maze &setPlayer(Field *p)
    {
        player = p;
        return *this;
    }
    Maze &setInitPlayerCoord(C coord)
    {
        playerInitPos = coord;
        return *this;
    }
    C getInitPos() { return playerInitPos; }
    // int lastRow(int index)
    // {
    //     if (index == 1) return height;
    //     if (index == 0) return height - 1;
    //     throw std::invalid_argument("invalid index");
    // }
    // int lastColumn(int index)
    // {
    //     if (index == 1) return width;
    //     if (index == 0) return width - 1;
    //     throw std::invalid_argument("invalid index");
    // }
    MazeMap getMap() { return map; }
    void reset(bool death = false)
    {
        if (death == true)
        {
            clearScreen();
            cout << setColorFgRGB({255, 0, 0}) << "YOU DIED" << endl;
            // cout << "IDIOT AHAHAHHA!!!!" << COLOR_RESET << endl;
            std::this_thread::sleep_for(std::chrono::seconds(2));
            clearScreen();
        }
        map.reset();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        turns = 0;
    }
    // void setMap(MazeMap m)
    // {
    //     map = m;
    //     // bool matches[2] = {
    //     //     (m.size() == height), //whether height is the same
    //     //     (m[0].size() == width) //whether width is the same
    //     // };
    //     // if (matches[0] && matches[1]) {
    //     //     map = m;
    //     //     return;
    //     // } else {
    //     //     if (!matches[0]) {
    //     //         throw std::invalid_argument("mismatching heights. your map: " + to_string(m.size()) + " map height: " + to_string(height));
    //     //     }
    //     //     if (!matches[1]) {
    //     //         throw std::invalid_argument("mismatching widths. your map: " + to_string(m[0].size()) + " map height: " + to_string(width));
    //     //     }
    //     // }
    // }
    string debugRender();
    string render();
    string render(int rX, int rY);
};

class Wall : public Field
{
public:
    bool disabled;
    string symbol = "#";
    Wall(C coords = C(), bool dis = false) : disabled(dis) {}
    bool isWalkable() override
    {
        if (disabled)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    string render() override
    {
        return disabled ? wrapText(wsWrap(symbol), setColorFgRGB({70, 70, 70})) : wrapText(wsWrap(symbol), setColorFgRGB({255, 255, 255}));
    }
};

class Walkable : public Field
{
public:
    bool isWalkable() override
    {
        return true;
    }
    virtual void on() {}
};

class Empty : public Walkable
{
public:
    string symbol = ".";

    string render() override
    {
        return wsWrap(symbol);
    }
    // void replace(Field *f)
    // {
    // }
};

class Chasm : public Walkable
{
public:
    string symbol = "X";
    bool hasBox = false;
    string render() override
    {
        return wrapText(wsWrap(symbol), setColorFgRGB({255, 0, 0}));
    }
    bool isWalkable() override
    {
        return true;
    }

    bool isDeep() override
    {
        return true;
    }

    bool kills() override
    {
        return true;
    }
    // void replace(Field *f)
    // {
    // }
};

class Goal : public Walkable
{
public:
    string symbol = "!";

    string render() override
    {
        return wrapText(wsWrap(symbol), setColorFgRGB({0, 255, 255}));
    }
    bool isWalkable() override
    {
        return true;
    }
    void on() override
    {
        clearScreen();
        fp::push_top(wrapText("goal reached!", setColorFgRGB({255, 255, 0})));
        cout << "YOU WON!!!!!" << endl;
        std::this_thread::sleep_for(std::chrono::seconds(2));
        clearScreen();
        currMaze->reset();
    }
    // void replace(Field *f)
    // {
    // }
};

class Movable : public Field
{
    /* ///under construxion/// */
private:
    // optional params

    bool _infMove = false;
    bool _pushable = false;

public:
    static Maze *currMaze;
    Field *on = nullptr;
    C initialPos;
    double speed = 0;
    // char dir = '';

    Movable(Maze *cMaze, C initPos, double spd)
    {
        currMaze = cMaze;
        speed = spd;
        initialPos = initPos;
    }

    Movable &infMove(bool b = true)
    {
        _infMove = b;
        return *this;
    }
    Movable &pushable(bool b = true)
    {
        _pushable = b;
        return *this;
    }

    virtual void start()
    {
        on = currMaze->map.getPoint(initialPos);
    }

    virtual void move(char dir, char mode = 'd', C dest = C(0, 0))
    {
    }
};

class Box : public Field
{
public:
    string symbol = "@";
    C initialPos;
    C pos;
    Field *on = nullptr;
    Maze *currMaze = nullptr;
    bool inHole;

    Box(C initPos, Maze *cMaze) : initialPos(initPos),
                                  pos(initPos),   // order is important because members are initialized
                                  currMaze(cMaze) // in the order they're declared in the class or smt
    {
        on = currMaze->map.getPoint(initialPos);
        inHole = (on->isDeep()) ? true : false;
    }

    void reset() override
    {
        currMaze->map.setPoint(pos, on);
        on->reset();
        on = currMaze->map.getPoint(initialPos);
        pos = initialPos;
        inHole = on->isDeep();
        currMaze->map.setPoint(initialPos, this);
    }

    bool isPushable() override
    {
        return (!inHole) ? true : false;
    }
    bool isWalkable() override
    {
        return (inHole) ? true : false;
    }
    string render() override
    {
        return (!inHole) ? wsWrap(symbol) : wrapText(wsWrap(symbol), setColorFgRGB({100, 100, 100}));
    }

    bool canPush(C dest)
    {
        if (currMaze->map.getPoint(pos + dest)->isWalkable())
        {
            return true;
        }
        return false;
    }

    bool push(C dest)
    {

        // cout << "original pos" << pos << endl;
        // cout << "dest" << dest << endl;
        // cout << "pointer below" << endl;
        // cout << currMaze->map.getPoint(pos + dest) << endl;
        // cin.ignore();
        // if (currMaze->map.getPoint(pos + dest))
        //     cout << "second call" << endl;
        //     cin.ignore();
        if (canPush(dest))
        {

            on = currMaze->map.getPoint(pos + dest);
            // cout << on << endl;
            // cin.ignore();
            pos = pos + dest;
            // cout << pos << endl;
            // cin.ignore();
            currMaze->map.setPoint(pos, this);

            if (on->isDeep())
            {
                inHole = true;
            }

            return true;
        }
        return false;
    }
    virtual ~Box() {}
};

class Player : public Field
{
public:
    // members
    string symbol = "P";
    C pos;
    C initialPos;
    Field *on = nullptr;
    Maze *currMaze = nullptr;
    Player() {} // constructor

    void setup(Maze *cMaze)
    {
        C initPos = cMaze->getInitPos();
        if (cMaze->map.getPoint(initPos))
        {
            currMaze = cMaze;
            initialPos = initPos;
            on = cMaze->map.getPoint(initialPos);
            pos = initPos;
        }
        else
        {
            cout << "fucking idiot\n";
            return;
        }
    }
    void setPos(C coords, bool update = true)
    {

        if (!update)
        {
            pos = coords;
            return;
        }

        currMaze->map.setPoint(pos, on);
        on = currMaze->map.getPoint(coords);
        pos = coords;
        currMaze->map.setPoint(coords, this);
    }
    void reset() override
    {

        // currMaze->map.setPoint(pos, on);
        // on = currMaze->map.getPoint(initialPos);
        // pos = initialPos;
        // currMaze->map.setPoint(initialPos, this);
        // currMaze->map.reset();

        // currMaze->map.setPoint(pos, on);
        // on = currMaze->map.getPoint(initialPos);
        // pos = initialPos;
        // currMaze->map.setPoint(initialPos, this);

        setPos(initialPos);
    }

    enum class code {
        OK = 0,
        QUIT = 1,
        INVALID = 2,
        RESET = 3,
        NONE = -1
    };

    // eventually use input proxy pls
    code move(char dir)
    {
        C amount(0, 0);
        switch (dir)
        {
        case 'w':
            amount.y++;
            break;
        case 's':
            amount.y--;
            break;
        case 'd':
            amount.x++;
            break;
        case 'a':
            amount.x--;
            break;
        case 'q':
            currMaze->reset();
            return code::QUIT;
        case 'r':
            currMaze->reset();
            return code::RESET;
        default:
            fp::push_bottom("invalid direction");
            return code::INVALID;
        }

        C dest = pos + amount;

        if (currMaze->map.getPoint(dest) == nullptr)
        {
            // fp::push_bottom(wrapText("y o u   c a n n o t   w a l k   h e r e .", colors::RED));
            for (auto &row : this->currMaze->map.map)
            {
                for (auto &field : row)
                {
                    field = nullptr;
                }
            }
            clearScreen();
            fp::clearBuffer();
            for (int i = 0; i < 500; i++)
            {
                fp::print(currMaze->render());
            }
            std::abort();
            return code::QUIT;
        }

        fp::push_top("on field type: " + string(typeid(*on).name()));
        if (currMaze->map.getPoint(dest)->isWalkable())
        {
            Walkable *walkCast;
            // if (currMaze->map.getPoint(dest)->getInto())
            // {
            currMaze->map.setPoint(pos, on); // return back the tile it was on
            cout << "np here 1" << endl;
            on = currMaze->map.getPoint(dest); // assign the tile it will be on before the pos is updated
            cout << on << endl;
            pos = dest;
            currMaze->map.setPoint(pos, this); // move the player in the map
            cout << "np here 2" << endl;
            walkCast = dynamic_cast<Walkable *>(on);
            // } else {
            //     currMaze->map.setPoint(pos, on); // return back the tile it was on
            //     cout << "np here 1" << endl;
            //     auto tel = dynamic_cast<Teleporter *>(currMaze->map.getPoint(dest));
            //     on = currMaze->map.getPoint(tel->dest->getPos()); // assign the tile it will be on before the pos is updated
            //     cout << on << endl;
            //     cout << "np here 2" << endl;
            //     walkCast = dynamic_cast<Walkable *>(currMaze->map.getPoint(dest));
            // }
            if (walkCast)
            {
                walkCast->on();
                // fp::push_top("ON CALLED!!!");
            }
            else
            {
                cout << "????????????" << endl;
                fp::push_bottom("????????????");
                return code::INVALID;
            }
            if (on->kills())
                currMaze->reset(true);
            return code::OK;
        }

        if (currMaze->map.getPoint(dest)->isPushable())
        {
            // what if some other thing was pushable, yet not a box?
            Box *box = dynamic_cast<Box *>(currMaze->map.getPoint(dest));
            // cout << box->pos.toString() << endl;
            // cin.ignore();

            if (!box)
            {
                cout << "BAD ABD ADBABDUSDUAS*DG*S*DADAD VSDUAS&*D" << endl;
                cin.ignore();
                return code::INVALID;
            }

            if (box->canPush(amount))
            {
                currMaze->map.setPoint(pos, on);
                on = box->on;
                pos = dest;
                box->push(amount);
                currMaze->map.setPoint(pos, this);
            }
            else
            {
                fp::push_bottom("not pushable");
                return code::INVALID;
            }
            return code::OK;
        }

        fp::push_top(colors::wrapText("invalid tile", setColorFgRGB({255, 0, 0})));
        return code::INVALID;
    }
    string render() override
    {
        return wsWrap(colors::wrapText(symbol, setColorFgRGB({255, 255, 0})));
    }

    friend std::ostream &operator<<(std::ostream &s, Player &f)
    {
        s << "on tile:" << f.on << endl;
        s << "init pos: " << f.initialPos << endl;
        s << "pos: " << f.pos << endl;
        s << "curr maze: " << f.currMaze << endl;
        return s;
    }
};

class Teleporter : public Walkable
{
public:
    string symbol = "O";

    Teleporter *dest = nullptr;
    void link(Teleporter *t, bool twoWay = false)
    {
        dest = t;

        if (twoWay)
        {
            t->dest = this;
        }
    }
    string render() override
    {
        return wsWrap(symbol);
    }

    bool kills() override
    {
        return false;
    }
    bool getInto() override
    {
        return false;
    }
    void on() override
    {
        std::stringstream ss;
        ss << "dest" << dest;

        fp::push_bottom(ss.str());
        cout << "x: " << (dest->getPos().x) << ", y: " << (dest->getPos().y) << endl;
        if (dest)
        {
            dynamic_cast<Player *>(currMaze->player)->setPos(dest->getPos());
            fp::push_top("set (supposedly)");
        }
        else
        {
            cout << "no dest" << endl;
            fp::push_top("no teleporter");
        }
    }
};

string Maze::render()
{
    return Maze::render(map.getWidth(), map.getHeight());
}

string Maze::debugRender()
{
    return "";
}

string Maze::render(int rX, int rY)
{

    struct Limit
    {
        int range;
        int start;
        int end;
        Limit(int r, char yorx, Player *player, MazeMap &map) : range(r)
        {
            if (yorx == 'y')
            {
                start = std::max((player->pos.y - range), 0);
                end = std::min((player->pos.y + range), map.getHeight());
            }
            else if (yorx == 'x')
            {
                start = std::max((player->pos.x - range), 0);
                end = std::min((player->pos.x + range), map.getWidth());
            }
            else
            {
                cout << "are you stupid?" << endl;
            }
        }
    };
    Limit limitY(rY, 'y', static_cast<Player *>(player), map);
    Limit limitX(rX, 'x', static_cast<Player *>(player), map);
    if ((limitY.end < limitY.start) || (limitX.end < limitX.start))
    {
        cout << "what the fuck" << endl;
        return "why is the start greater than the end";
    }
    string frame;
    for (int y : range(limitY.end - limitY.start, limitY.start, 'r'))
    {
        for (int x : range(limitX.end - limitX.start, limitX.start))
        {
            // cout << map.getPoint(C(x,y))->render();
            if (map.getPoint(C(x, y)) == nullptr)
            {
                std::random_device rd;
                std::mt19937 gen(rd());
                std::uniform_int_distribution<int> randchar(69, 666);
                std::uniform_int_distribution<int> randbyte(200, 255);
                string result{static_cast<char>(randchar(gen))};
                frame += wrapText(wsWrap(result), setColorFgRGB({255, 0, 0}));
                continue;
            }
            frame += map.getPoint(C(x, y))->render();
        }
        // cout << endl;
        frame += "\n";
    }
    return frame;
}

class Menu
{
private:
    bool live = true;
    // int result = 0;
public:
    string title;
    vector<string> options;
    int focusedOpt = 0;
    std::pair<int, string> result = {0, options[0]};

    Menu(string title, vector<string> options) : title(title), options(options) {}
    bool shouldClose()
    {
        return live;
    }

    // int result() {
    //     return result;
    // }

    Menu &submit()
    {
        live = false;
        result = {focusedOpt, options[focusedOpt]};
        return *this;
    }

    bool ask()
    {
        char dir;
        cin >> dir;
        cin.ignore(9999, '\n');
        if (dir == 'w')
        {
            std::cout << "up" << std::endl;
            focusedOpt = std::max<int>(0, focusedOpt - 1);
            // focusedOpt--;
        }
        else if (dir == 's')
        {
            std::cout << "down" << std::endl;
            focusedOpt = std::min<int>(options.size() - 1, focusedOpt + 1);
            // focusedOpt++;
        }
        else if (dir == 'e')
        {
            submit();
        }
        else
        {
            cout << "invalid direction" << endl;
        }
        return shouldClose();
    }

    Menu &show()
    {
        clearScreen();

        int padding = 0;

        // cout << string(title.length() + padding, '-') << endl;
        cout << string(padding / 2, ' ') + title + string(padding / 2, ' ') << endl;
        // cout << string(title.length() + padding, '-') << endl;
        cout << "\n";

        for (int i = 0; i < options.size(); i++)
        {
            cout << (options[i] + (focusedOpt == i ? " <" : "")) << endl;
        }

        cout << "\nW: up\nS: down\nE: submit\n>";

        return *this;
    }
};

class MainMenu
{
    MainMenu() {}
};

class GameState
{
public:
    static Maze *maze;
    static Player *player;
    static std::map<string, Maze *> mazes;

    static void setMaze(Maze *m)
    {
        maze = m;
    }

    static Maze *getMaze()
    {
        return GameState::maze;
    }

    static Player *getPlayer()
    {
        return player;
    }

    static void setPlayer(Field *p)
    {
        player = dynamic_cast<Player *>(p);

        for (auto pair : mazes)
        {
            pair.second->setPlayer(p);
        }
    }
};
Maze *GameState::maze = nullptr;
Player *GameState::player = nullptr;
std::map<string, Maze *> GameState::mazes;

using GS = GameState;

int main()
{

    // SetConsoleTitle("MASE 1920");
    // cout << menu.options[menu.result] << endl;

    Player player;

    Maze maze1;
    maze1
        .setMap(MazeMap(12, 12))
        .setPlayer(&player)
        .setInitPlayerCoord(C(1, 1));
    maze1.map.createBorders<Wall, Empty>();
    maze1.map.drawLine(C(1, 5), C(11, 5), new Chasm());
    maze1.map.drawLine(C(1, 6), C(11, 6), new Chasm());
    maze1.map.setPoint(C(3, 3), new Box(C(3, 3), &maze1));
    maze1.map.setPoint(C(4, 3), new Box(C(4, 3), &maze1));
    maze1.map.setPoint(C(9, 9), new Goal());

    Maze maze2;
    maze2
        .setMap(MazeMap(15, 8))
        .setPlayer(&player)
        .setInitPlayerCoord(C(1, 1));
    maze2.map.createBorders<Chasm, Empty>();
    maze2.map.setPoint(C(13, 6), new Goal());
    maze2.map.drawLine(C(2, 1), C(2, 6), new Chasm());
    maze2.map.drawLine(C(4, 6), C(4, 1), new Chasm());
    maze2.map.drawLine(C(6, 1), C(6, 6), new Chasm());
    maze2.map.drawLine(C(8, 6), C(8, 1), new Chasm());
    maze2.map.drawLine(C(10, 1), C(10, 6), new Chasm());
    maze2.map.drawLine(C(12, 6), C(12, 1), new Chasm());
    maze2.map.fixMap();

    Maze maze3;

    maze3
        .setMap(MazeMap(15, 15))
        .setPlayer(&player)
        .setInitPlayerCoord(C(7, 7));
    maze3.map.createBorders<Wall, Empty>();

    // Teleporter *tel1 = new Teleporter();
    // Teleporter *tel2 = new Teleporter();
    // Teleporter *tel3 = new Teleporter();

    // tel1->link(tel2, true);
    // tel3->link(tel2);
    maze3.map.setPoint(C(3, 3), nullptr);
    maze3.map.setPoint(C(9, 9), nullptr);
    maze3.map.setPoint(C(3, 6), nullptr);

    maze3.map.fixMap();

    GS::mazes["boxes"] = &maze1;
    GS::mazes["deadly walls"] = &maze2;
    GS::mazes["empty"] = &maze3;
    vector<string> keys;
    for (const auto &pair : GS::mazes)
    {
        keys.push_back(pair.first);
    }

    while (true)
    {
        Menu menu(R"( _____  __  __                    _   _____   __ 
/__   \/__\/__\  /\/\    /\/\    /_\ / _  /  /__\
  / /\/_\ / \// /    \  /    \  //_\\\// /  /_\  
 / / //__/ _  \/ /\/\ \/ /\/\ \/  _  \/ //\//__  
 \/  \__/\/ \_/\/    \/\/    \/\_/ \_/____/\__/  
                                                 )",
                  keys);
        while (menu.show().ask())
            ;

        Maze *choice = GS::mazes.find(menu.result.second)->second;

        GS::setPlayer(dynamic_cast<Field *>(&player));

        GS::setMaze(choice);

        player.setup(GS::maze);
        GS::maze->map.setPoint(GS::maze->getInitPos(), &player);
        FramePrinter::print(GS::maze->render(), {{}, {"turns: " + to_string(GS::maze->turns++)}});
        Player::code code = Player::code::NONE;
        while (code != Player::code::QUIT)
        {
            char dir;
            // cout << "dest tel1: "<< tel1->dest << endl;
            // cout << "dest tel2: "<< tel2->dest << endl;
            // cout << "dest tel3: "<< tel3->dest << endl;
            cout << "Choose direction (WASD): ";
            cin >> dir;
            std::this_thread::sleep_for(std::chrono::milliseconds(33));
            code = player.move(dir);
            FramePrinter::print(GS::maze->render(), {{}, {"turns: " + to_string(GS::maze->turns++), "Press Q for Menu"}});
        }
    }
    return 0;
}