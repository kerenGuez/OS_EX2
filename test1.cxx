#include "hw2_test.h"
#include <stdio.h>
#include <iostream>
#include <cassert>
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

using namespace std;

enum clearances {
    N = 0,
    S = 1,
    M = 2,
    C = 4,
    SM = 3,
    SC = 5,
    MC = 6,
    SMC = 7
};

void PrintCurrentProcessClearances() {
    int Sc = get_sec('s');
    int Mc = get_sec('m');
    int Cc = get_sec('c');

    cout << "Current process clearances: ";

    if (Sc == 1) {
        cout << "S ";
    } else {
        cout << "N ";
    }

    if (Mc == 1) {
        cout << "M ";
    } else {
        cout << "N ";
    }

    if (Cc == 1) {
        cout << "C ";
    } else {
        cout << "N ";
    }
}

void PrintProcessClearancesByPID(int pid) {
    int Sc = check_sec(pid, 's');

    if (Sc == -1) {
        int err = errno;

        if (err == EINVAL) {
            cout << "Invalid arguments";
        } else if (err == EPERM) {
            cout << "Process does not have the S clearance so it cannot check the S clearance of another process";
        } else if (err == ESRCH) {
            cout << "Process does not exist";
        }
    }

    int Mc = check_sec(pid, 'm');

    if (Mc == -1) {
        int err = errno;

        if (err == EINVAL) {
            cout << "Invalid arguments";
        } else if (err == EPERM) {
            cout << "Process does not have the M clearance so it cannot check the M clearance of another process";
        } else if (err == ESRCH) {
            cout << "Process does not exist";
        }
    }

    int Cc = check_sec(pid, 'c');

    if (Cc == -1) {
        int err = errno;

        if (err == EINVAL) {
            cout << "Invalid arguments";
        } else if (err == EPERM) {
            cout << "Process does not have the C clearance so it cannot check the C clearance of another process";
        } else if (err == ESRCH) {
            cout << "Process does not exist";
        }
    }

    cout << "Process clearances: ";

    if (Sc == 1) {
        cout << "S ";
    } else {
        cout << "N ";
    }

    if (Mc == 1) {
        cout << "M ";
    } else {
        cout << "N ";
    }

    if (Cc == 1) {
        cout << "C ";
    } else {
        cout << "N ";
    }
}

// returns the current process clearances as an enum with range 0-7
clearances GetCurrentClearances() {
    int Sc = get_sec('s');
    int Mc = get_sec('m');
    int Cc = get_sec('c');

    try {
        if (Sc == -1 || Mc == -1 || Cc == -1) {
            if (errno == EINVAL) {
                throw ("Error: Invalid arguments");
            } else {
                throw ("Error: Process should always be able to check its own clearances");
            }
        }
    } catch (string e) {
        cout << e << endl;
    }

    if (Sc == 1 && Mc == 1 && Cc == 1) {
        return SMC;
    } else if (Sc == 1 && Mc == 1 && Cc == 0) {
        return SM;
    } else if (Sc == 1 && Mc == 0 && Cc == 1) {
        return SC;
    } else if (Sc == 0 && Mc == 1 && Cc == 1) {
        return MC;
    } else if (Sc == 1 && Mc == 0 && Cc == 0) {
        return S;
    } else if (Sc == 0 && Mc == 1 && Cc == 0) {
        return M;
    } else if (Sc == 0 && Mc == 0 && Cc == 1) {
        return C;
    } else {
        return N;
    }
}

int SetCurrentClearances(clearances set) {
    int S = set & 1;
    int M = set & 2;
    int C = set & 4;

    int r = set_sec(S, M, C);

    try {
        if (r == -1) {
            if (errno == EINVAL) {
                throw ("Error: Invalid arguments");
            } else if (errno == EPERM) {
                throw ("Error: Process does not have root privilege, did you forget sudo?");
            } else {
                throw ("Error: Process should always be able to set its own clearances");
            }
        }
    } catch (string e) {
        cout << e << endl;
    }

    assert(r == 0);
    return 1;
}

/*
clearances getProcessClearancesAsRoot(pid_t pid) {
    // Functionality to check set_sec_branch skipped for now
}

void CheckInitClearances(clearances init_c) {
    // Functionality to check set_sec_branch skipped for now
}

void CheckSetSecBranch() {
    // Functionality to check set_sec_branch skipped for now
}

void recursiveSetSecBranch(int height) {
    // Functionality to check recursive branching skipped for now
}
*/

void CheckSetSec() {
    clearances old_f = GetCurrentClearances();

    // Test all combinations of clearances
    for (int s = 0; s <= 1; ++s) {
        for (int m = 0; m <= 1; ++m) {
            for (int c = 0; c <= 1; ++c) {
	    	cout << "Trying combination: S=" << s << ", M=" << m << ", C=" << c << endl;
		set_sec(s, m, c);
		cout << "get sec = " << get_sec('c') << "expecting" << c << endl;
                assert(get_sec('s') == s);
                assert(get_sec('m') == m);
                assert(get_sec('c') == c);
            }
        }
    }

    SetCurrentClearances(old_f);
}

int main() {
    cout << endl;
    cout << "-------------- WELCOME TO THIS TEST OF HW2 ----------------" << endl;
    cout << "This test is *NOT* official, so it may not be correct" << endl;
    cout << endl;

    clearances init = GetCurrentClearances();
    if (init != N) {
        cout << "Init clearances: " << init << " and is not NNN(=0)!!" << endl;
        cout << "Try rebooting your system." << endl;
        return 0;
    }

    CheckSetSec();  // Only check set_sec functionality

    cout << "You !!!!!!PASSED*!!!!!!!!! *if there is not assertions error printed above" << endl;
    cout << "Remember that this test is not official, so it may not be correct" << endl;
    cout << endl;

    return 0;
}

