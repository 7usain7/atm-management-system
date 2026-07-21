# ATM Management System

A robust, feature-complete **Terminal-based ATM Management System** written in C. This application allows users to register, log in, manage multiple bank accounts, execute financial transactions, calculate compound/fixed interest, and transfer account ownership securely.

---

## 🌟 Key Features

### 👤 User Authentication & Management

- **User Registration**: Create new accounts with unique usernames and auto-incremented User IDs.
- **Password Privacy**: Masks password typing using terminal flag control (`termios`).
- **Duplicate Prevention**: Prevents duplicate username registrations with explicit error feedback.

### 🏦 Account Management

- **Account Creation**: Create bank accounts with auto-generated unique Record IDs and calendar date validation (`mm/dd/yyyy`).
- **Supported Account Types**:
  - `saving`: **7% annual interest** (calculated monthly).
  - `current`: Standard checking account (no interest).
  - `fixed01`: **4% interest** (1-year maturity account).
  - `fixed02`: **5% annual interest / 10% total** (2-year maturity account).
  - `fixed03`: **8% annual interest / 24% total** (3-year maturity account).
- **Account Updates**: Update phone number or country for owned accounts.
- **Account Removal**: Delete owned accounts cleanly from persistent storage.

### 💳 Transactions & Ownership Transfer

- **Deposit & Withdraw**: Execute deposits and withdrawals on `saving` and `current` accounts.
- **Overdraft Guard**: Prevents withdrawing an amount exceeding the current available balance.
- **Fixed Account Protection**: Blocks deposits and withdrawals on fixed maturity accounts (`fixed01`, `fixed02`, `fixed03`).
- **Ownership Transfer**: Reassign account ownership to another valid user with collision checks (prevents duplicate account numbers for the recipient).

### 🖥️ User Experience & TUI

- **Standardized Terminal UI**: Clean `\t\t` double-tab centered alignment across all menus and prompts.
- **Universal Cancellation**: Every sub-prompt includes `[0]` to cancel and return to the main menu.
- **Robust Input Sanitization**: Prevents crashes on blank lines, extra spaces, or non-numeric entries (`readStringInput` & `readIntInput`).

---

## 📂 Project Structure

```
.
├── Makefile              # Automated build recipe with -Wall -Wextra flags
├── README.md             # Project documentation
├── data/
│   ├── records.txt       # Account records data storage
│   └── users.txt         # User credentials data storage
└── src/
    ├── auth.c            # Registration, login, and string/integer input helpers
    ├── header.h          # Data structures and function prototypes
    ├── main.c            # Interactive main menu and session initialization
    └── system.c          # Account CRUD, interest calculator, and transactions
```

---

## 🛠️ Building & Running

### Prerequisites

- GCC or Clang compiler
- GNU Make

### Build Commands

To compile the application:

```bash
make
```

To run the application:

```bash
./atm
```

To perform a clean rebuild:

```bash
make clean && make
```

---

## 💾 Data Persistence Format

### `data/users.txt`

Stores user credentials in the format:

```text
<id> <username> <password>
```

_Example:_

```text
0 Alice q1w2e3r4t5y6
1 Michel q1w2e3r4t5y6
```

### `data/records.txt`

Stores account records in the format:

```text
<record_id> <user_id> <username> <account_number> <mm/dd/yyyy> <country> <phone> <balance> <type>
```

_Example:_

```text
0 0 Alice 834213 10/10/2012 Spain 999888777 1301.20 saving
1 1 Michel 3212 10/10/2012 UK 12345 1001.20 fixed03
```

---

## 🔑 Default Test Credentials

You can test the application using existing accounts in `data/users.txt`:

| Username | Password       |
| :------- | :------------- |
| `Alice`  | `q1w2e3r4t5y6` |
| `Michel` | `q1w2e3r4t5y6` |
| `Marcus` | `q1w2e3r4t5y6` |

---

## 📄 License

This project is proprietary. The code is publicly visible for portfolio and viewing purposes only. No unauthorized copying, modification, or distribution is permitted. See `LICENSE` for details.
