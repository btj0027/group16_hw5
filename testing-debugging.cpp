#include <iostream>
#include <cassert>
#include <ctime>

using namespace std;
// Constants

const int TOTAL_DUELS = 10000;
const int AARON_SHOT_RANGE = 3;
const int BOB_SHOT_RANGE = 2;
const int CHARLIE_SHOT_RANGE = 1;

// Global variables

bool strategy2_first_shot = true;

bool display_output = true;

int test_shot_result = -1;



// Function Prototypes

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);

void Aaron_shoots1(bool& B_alive, bool& C_alive);

void Bob_shoots(bool& A_alive, bool& C_alive);

void Charlie_shoots(bool& A_alive, bool& B_alive);

void Aaron_shoots2(bool& B_alive, bool& C_alive);


// Unit test drivers

void test_at_least_two_alive();

void test_Aaron_shoots1();

void test_Bob_shoots();

void test_Charlie_shoots();

void test_Aaron_shoots2();


// Simulation functions

void simulate_strategy1(int& Aaron_wins, int& Bob_wins, int& Charlie_wins);

void simulate_strategy2(int& Aaron_wins, int& Bob_wins, int& Charlie_wins);


// Helper function

bool shot_hits(int denominator);



int main()
{
    srand(time(0));

    cout << "*** Welcome to Group16's Duel Simulator ***" << endl;
    cout << endl;

    // Unit Testing

    test_at_least_two_alive();

    cout << endl;

    test_Aaron_shoots1();

    cout << endl;

    test_Bob_shoots();

    cout << endl;

    test_Charlie_shoots();

    cout << endl;

    test_Aaron_shoots2();

    cout << endl;


    
    // Strategy 1 Simulation 

    int Aaron_wins1 = 0;
    int Bob_wins1 = 0;
    int Charlie_wins1 = 0;

    cout << "Ready to test strategy 1 (run 10,000 times):" << endl;

    display_output = false;

    simulate_strategy1(Aaron_wins1, Bob_wins1, Charlie_wins1);

    display_output = true;

    cout << "..." << endl;
    cout << "..." << endl;
    cout << "..." << endl;

    cout << "Aaron won " << Aaron_wins1 << "/" << TOTAL_DUELS
         << " duels or "
         << (double)Aaron_wins1 / TOTAL_DUELS * 100 << "%" << endl;

    cout << "Bob won " << Bob_wins1 << "/" << TOTAL_DUELS
         << " duels or "
         << (double)Bob_wins1 / TOTAL_DUELS * 100 << "%" << endl;

    cout << "Charlie won " << Charlie_wins1 << "/" << TOTAL_DUELS
         << " duels or "
         << (double)Charlie_wins1 / TOTAL_DUELS * 100 << "%" << endl;

    // Strategy 2 Simulation

    int Aaron_wins2 = 0;
    int Bob_wins2 = 0;
    int Charlie_wins2 = 0;

    cout << "Ready to test strategy 2 (run 10,000 times):" << endl;
    cout << endl;


    display_output = false;

    simulate_strategy2(Aaron_wins2, Bob_wins2, Charlie_wins2);

    display_output = true;

    cout << "..." << endl;
    cout << "..." << endl;
    cout << "..." << endl;

    cout << "Aaron won " << Aaron_wins2 << "/" << TOTAL_DUELS
         << " duels or "
         << (double)Aaron_wins2 / TOTAL_DUELS * 100 << "%" << endl;

    cout << "Bob won " << Bob_wins2 << "/" << TOTAL_DUELS
         << " duels or "
         << (double)Bob_wins2 / TOTAL_DUELS * 100 << "%" << endl;

    cout << "Charlie won " << Charlie_wins2 << "/" << TOTAL_DUELS
         << " duels or "
         << (double)Charlie_wins2 / TOTAL_DUELS * 100 << "%" << endl;

    // Compare Strategies

    cout << endl;

    if (Aaron_wins2 > Aaron_wins1)
    {
        cout << "Strategy 2 is better than strategy 1." << endl;
    }
    else
    {
        cout << "Strategy 1 is better than strategy 2." << endl;
    }

    return 0;
}

// Determine if a shot hits

bool shot_hits(int denominator)
{
    if (test_shot_result != -1)
    {
        return test_shot_result == 1;
    }

    return rand() % denominator == 0;
}

// Determine if at least two duelists are alive

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive)
{
    return (A_alive + B_alive + C_alive) >= 2;
}

// Aaron's shooting strategy 1

void Aaron_shoots1(bool& B_alive, bool& C_alive)
{
    if (C_alive)
    {
        if (display_output)
            cout << "Aaron is shooting at Charlie" << endl;

        if (shot_hits(AARON_SHOT_RANGE))
        {
            C_alive = false;

            if (display_output)
                cout << "Charlie is dead." << endl;
        }
        else
        {
            if (display_output)
                cout << "Aaron misses." << endl;
        }
    }
    else if (B_alive)
    {
        if (display_output)
            cout << "Aaron is shooting at Bob" << endl;

        if (shot_hits(AARON_SHOT_RANGE))
        {
            B_alive = false;

            if (display_output)
                cout << "Bob is dead." << endl;
        }
        else
        {
            if (display_output)
                cout << "Aaron misses." << endl;
        }
    }
}


// Bob's shooting strategy

void Bob_shoots(bool& A_alive, bool& C_alive)
{
    if (C_alive)
    {
        if (display_output)
            cout << "Bob is shooting at Charlie" << endl;

        if (shot_hits(BOB_SHOT_RANGE))
        {
            C_alive = false;

            if (display_output)
                cout << "Charlie is dead." << endl;
        }
        else
        {
            if (display_output)
                cout << "Bob misses." << endl;
        }
    }
    else if (A_alive)
    {
        if (display_output)
            cout << "Bob is shooting at Aaron" << endl;

        if (shot_hits(BOB_SHOT_RANGE))
        {
            A_alive = false;

            if (display_output)
                cout << "Aaron is dead." << endl;
        }
        else
        {
            if (display_output)
                cout << "Bob misses." << endl;
        }
    }
}

// Charlie's shooting strategy

void Charlie_shoots(bool& A_alive, bool& B_alive)
{
    if (B_alive)
    {
        if (display_output)
            cout << "Charlie is shooting at Bob" << endl;

        B_alive = false;

        if (display_output)
            cout << "Bob is dead." << endl;
    }
    else if (A_alive)
    {
        if (display_output)
            cout << "Charlie is shooting at Aaron" << endl;

        A_alive = false;

        if (display_output)
            cout << "Aaron is dead." << endl;
    }
}

// Aaron's shooting strategy 2

void Aaron_shoots2(bool& B_alive, bool& C_alive)
{
    if (strategy2_first_shot)
    {
        if (display_output)
        {
            cout << "Aaron intentionally misses his first shot" << endl;
            cout << "Both Bob and Charlie are alive." << endl;
        }

        strategy2_first_shot = false;

        return;
    }

    Aaron_shoots1(B_alive, C_alive);
}

// Unit Test 1: at_least_two_alive

void test_at_least_two_alive()
{
    cout << "Unit Testing 1: Function - at_least_two_alive()" << endl;

    cout << "Case 1: Aaron alive, Bob alive, Charlie alive" << endl;
    assert(true == at_least_two_alive(true, true, true));
    cout << "Case passed ..." << endl;

    cout << "Case 2: Aaron dead, Bob alive, Charlie alive" << endl;
    assert(true == at_least_two_alive(false, true, true));
    cout << "Case passed ..." << endl;

    cout << "Case 3: Aaron alive, Bob dead, Charlie alive" << endl;
    assert(true == at_least_two_alive(true, false, true));
    cout << "Case passed ..." << endl;

    cout << "Case 4: Aaron alive, Bob alive, Charlie dead" << endl;
    assert(true == at_least_two_alive(true, true, false));
    cout << "Case passed ..." << endl;

    cout << "Case 5: Aaron dead, Bob dead, Charlie alive" << endl;
    assert(false == at_least_two_alive(false, false, true));
    cout << "Case passed ..." << endl;

    cout << "Case 6: Aaron dead, Bob alive, Charlie dead" << endl;
    assert(false == at_least_two_alive(false, true, false));
    cout << "Case passed ..." << endl;

    cout << "Case 7: Aaron alive, Bob dead, Charlie dead" << endl;
    assert(false == at_least_two_alive(true, false, false));
    cout << "Case passed ..." << endl;

    cout << "Case 8: Aaron dead, Bob dead, Charlie dead" << endl;
    assert(false == at_least_two_alive(false, false, false));
    cout << "Case passed ..." << endl;
}

// Unit Test 2: Aaron_shoots1

void test_Aaron_shoots1()
{
    cout << "Unit Testing 2: Function Aaron_shoots1()" << endl;

    bool B_alive;
    bool C_alive;

    cout << "Case 1: Bob alive, Charlie alive" << endl;

    B_alive = true;
    C_alive = true;

    test_shot_result = 0;

    Aaron_shoots1(B_alive, C_alive);

    assert(B_alive == true && C_alive == true);

    cout << "Case passed ..." << endl;


    cout << "Case 2: Bob dead, Charlie alive" << endl;

    B_alive = false;
    C_alive = true;

    test_shot_result = 1;

    Aaron_shoots1(B_alive, C_alive);

    assert(B_alive == false && C_alive == false);

    cout << "Case passed ..." << endl;


    cout << "Case 3: Bob alive, Charlie dead" << endl;

    B_alive = true;
    C_alive = false;

    test_shot_result = 0;

    Aaron_shoots1(B_alive, C_alive);

    assert(B_alive == true && C_alive == false);

    cout << "Case passed ..." << endl;

    test_shot_result = -1;
}

// Unit Test 3: Bob_shoots

void test_Bob_shoots()
{
    cout << "Unit Testing 3: Function Bob_shoots()" << endl;

    bool A_alive;
    bool C_alive;

    cout << "Case 1: Aaron alive, Charlie alive" << endl;

    A_alive = true;
    C_alive = true;

    test_shot_result = 1;

    Bob_shoots(A_alive, C_alive);

    assert(A_alive == true && C_alive == false);

    cout << "Case passed ..." << endl;


    cout << "Case 2: Aaron dead, Charlie alive" << endl;

    A_alive = false;
    C_alive = true;

    test_shot_result = 0;

    Bob_shoots(A_alive, C_alive);

    assert(A_alive == false && C_alive == true);

    cout << "Case passed ..." << endl;


    cout << "Case 3: Aaron alive, Charlie dead" << endl;

    A_alive = true;
    C_alive = false;

    test_shot_result = 1;

    Bob_shoots(A_alive, C_alive);

    assert(A_alive == false && C_alive == false);

    cout << "Case passed ..." << endl;

    test_shot_result = -1;
}

// Unit Test 4: Charlie_shoots

void test_Charlie_shoots()
{
    cout << "Unit Testing 4: Function Charlie_shoots()" << endl;

    bool A_alive;
    bool B_alive;

    cout << "Case 1: Aaron alive, Bob alive" << endl;

    A_alive = true;
    B_alive = true;

    Charlie_shoots(A_alive, B_alive);

    assert(A_alive == true && B_alive == false);

    cout << "Case passed ..." << endl;


    cout << "Case 2: Aaron dead, Bob alive" << endl;

    A_alive = false;
    B_alive = true;

    Charlie_shoots(A_alive, B_alive);

    assert(A_alive == false && B_alive == false);

    cout << "Case passed ..." << endl;


    cout << "Case 3: Aaron alive, Bob dead" << endl;

    A_alive = true;
    B_alive = false;

    Charlie_shoots(A_alive, B_alive);

    assert(A_alive == false && B_alive == false);

    cout << "Case passed ..." << endl;
}

// Unit Test 5: Aaron_shoots2

void test_Aaron_shoots2()
{
    cout << "Unit Testing 5: Function Aaron_shoots2()" << endl;

    bool B_alive;
    bool C_alive;

    strategy2_first_shot = true;

    cout << "Case 1: Bob alive, Charlie alive" << endl;

    B_alive = true;
    C_alive = true;

    Aaron_shoots2(B_alive, C_alive);

    assert(B_alive == true && C_alive == true);

    cout << "Case passed ..." << endl;


    cout << "Case 2: Bob dead, Charlie alive" << endl;

    B_alive = false;
    C_alive = true;

    test_shot_result = 1;

    Aaron_shoots2(B_alive, C_alive);

    assert(B_alive == false && C_alive == false);

    cout << "Case passed ..." << endl;


    cout << "Case 3: Bob alive, Charlie dead" << endl;

    B_alive = true;
    C_alive = false;

    test_shot_result = 0;

    Aaron_shoots2(B_alive, C_alive);

    assert(B_alive == true && C_alive == false);

    cout << "Case passed ..." << endl;

    test_shot_result = -1;

    strategy2_first_shot = true;
}

// Strategy 1

void simulate_strategy1(int& Aaron_wins, int& Bob_wins, int& Charlie_wins)
{
    for (int i = 0; i < TOTAL_DUELS; i++)
    {
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;

        while (at_least_two_alive(A_alive, B_alive, C_alive))
        {
            if (A_alive)
                Aaron_shoots1(B_alive, C_alive);

            if (at_least_two_alive(A_alive, B_alive, C_alive) && B_alive)
                Bob_shoots(A_alive, C_alive);

            if (at_least_two_alive(A_alive, B_alive, C_alive) && C_alive)
                Charlie_shoots(A_alive, B_alive);
        }

        if (A_alive)
            Aaron_wins++;

        else if (B_alive)
            Bob_wins++;

        else if (C_alive)
            Charlie_wins++;
    }
}

// Strategy 2 Simulation (Aaron intentionally misses his first shot)

void simulate_strategy2(int& Aaron_wins, int& Bob_wins, int& Charlie_wins)
{
    for (int i = 0; i < TOTAL_DUELS; i++)
    {
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;

        strategy2_first_shot = true;

        while (at_least_two_alive(A_alive, B_alive, C_alive))
        {
            if (A_alive)
                Aaron_shoots2(B_alive, C_alive);

            if (at_least_two_alive(A_alive, B_alive, C_alive) && B_alive)
                Bob_shoots(A_alive, C_alive);

            if (at_least_two_alive(A_alive, B_alive, C_alive) && C_alive)
                Charlie_shoots(A_alive, B_alive);
        }

        if (A_alive)
            Aaron_wins++;

        else if (B_alive)
            Bob_wins++;

        else if (C_alive)
            Charlie_wins++;
    }
}