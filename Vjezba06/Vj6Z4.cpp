// Vjezba 6, zadatak 4: napisite klasu Board iznad main.

#include <iostream>

// ovdje napisite klasu Board
class Board
{
    char *data;
    int r;
    int c;

    public:
        Board(int rows, int cols, char border) : data(new char[rows * cols]), r(rows), c(cols)
        {
            for(int i = 0; i < r; i++)
            {
                for(int j = 0; j < c; j++)
                {
                    if(i == 0 || j == 0 || i == r - 1 || j == c - 1)
                        data[i * c + j] = border;
                    else
                        data[i * c + j] = ' ';
                }
            }
        }

        Board(const Board& oth) : data(new char[oth.r * oth.c]), r(oth.r), c(oth.c)
        {
            for(int i = 0; i < r * c; i++)
                data[i] = oth.data[i];
        }

        ~Board()
        {
            delete[] data;
        }

        void set(int i, int j, char ch)
        {
            if(i > 0 && i < r - 1 && j > 0 && j < c - 1)
                data[i * c + j] = ch;
        }

        char get(int i, int j) const
        {
            return data[i * c + j];
        }

        int rows() const
        {
            return r;
        }

        int cols() const
        {
            return c;
        }

        void print() const
        {
            for(int i = 0; i < r; i++)
            {
                for(int j = 0; j < c; j++)
                    std::cout << data[i * c + j];
                std::cout << '\n';
            }
        }
};

int main()
{
    Board b(4, 8, '#');
    b.set(1, 2, '@');
    Board copy = b;          // copy konstruktor
    copy.set(2, 5, '*');
    copy.set(0, 0, '!');     // rub se ne mijenja
    b.print();
    copy.print();
    std::cout << copy.rows() << ' ' << copy.cols() << ' '
              << copy.get(2, 5) << '\n';
    return 0;
}

/*
Ocekivani ispis:

    ########
    # @    #
    #      #
    ########
    ########
    # @    #
    #    * #
    ########
    4 8 *
*/
