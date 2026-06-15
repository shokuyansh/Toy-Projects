#include <cctype>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

struct Todo {
  std::string todo;
  bool done = false;
};
std::vector<Todo> TODOS;

bool valid_todo_text(const std::string &text) {
  bool has_visible_char = false;

  for (char ch : text) {
    unsigned char c = static_cast<unsigned char>(ch);

    if (!std::isprint(c)) {
      return false;
    }

    if (!std::isspace(c)) {
      has_visible_char = true;
    }
  }

  return has_visible_char;
}

void invalid_input() {
  std::cout << "Try again!\n";
  std::cin.clear();
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

char is_done(const Todo &t) {
  if (t.done)
    return 'X';
  return ' ';
}

bool valid_todo_num(const int todo_num) {
  if (todo_num < 0)
    return false;
  if (todo_num >= static_cast<int>(TODOS.size()))
    return false;
  return true;
}

int get_todo_num_from_user() {
  while (true) {
    int todo_num = {};
    std::cin >> todo_num;
    if (std::cin.fail()) {
      invalid_input();
      continue;
    }
    todo_num = todo_num - 1;
    if (valid_todo_num(todo_num))
      return todo_num;
    else {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "\nInvalid todo num\n";
    }
  }
}

void add_todo() {
  std::string todo_input;
  while (!valid_todo_text(todo_input)) {
    std::cout << "What would you like to add?\n";
    std::getline(std::cin, todo_input);
    if (!valid_todo_text(todo_input)) {
      std::cout << "Please enter a valid todo.\n";
      continue;
    }
  }
  TODOS.push_back({todo_input});
  std::cout << "TODO Added!\n";
}

void show_todo() {
  std::cout << "\nTodo List: \n";
  for (int t = 0; t < TODOS.size(); ++t) {
    std::cout << t + 1 << ". " << "[" << is_done(TODOS[t]) << "] "
              << TODOS[t].todo << std::endl;
  }
  std::cout << "\n";
}

void mark_todo_done() {
  if (TODOS.empty()) {
    std::cout << "No todos yet.\n";
    return;
  }
  show_todo();
  std::cout << "\nWhich Todo number should be marked done: ";
  int todo_num = get_todo_num_from_user();
  TODOS[todo_num].done = true;
  std::cout << "\n TODO marked as Done!";
  show_todo();
}
void update_todo() {
  if (TODOS.empty()) {
    std::cout << "No todos yet.\n";
    return;
  }
  show_todo();
  std::cout << "\nWhich Todo number should be updated: ";
  int todo_num = get_todo_num_from_user();
  Todo &t = TODOS[todo_num];
  std::string updated_todo = {};
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  while (!valid_todo_text(updated_todo)) {
    std::cout << "\nInput updated todo : \n";
    std::getline(std::cin, updated_todo);
    if (!valid_todo_text(updated_todo)) {
      std::cout << "Please enter a valid todo.\n";
      continue;
    }
  }
  t.todo = updated_todo;
  std::cout << "\n.....Todo Updated!........\n";
  show_todo();
}

void delete_todo() {
  if (TODOS.empty()) {
    std::cout << "No todos yet.\n";
    return;
  }
  show_todo();
  std::cout << "\n Which Todo number should be deleted?";
  int todo_num = get_todo_num_from_user();
  TODOS.erase(TODOS.begin() + todo_num);
  std::cout << "\nDeleted Todo.\n";
  std::cout << "\n Updated Todo list : \n";
  show_todo();
}

void show_menu() {
  std::cout << "Welcome to CLI Todo!" << std::endl;
  std::cout << "Menu : " << std::endl;
  std::cout << "1. Add to the todo list.\n";
  std::cout << "2. Show todo list.\n";
  std::cout << "3. Mark Todo Done.\n";
  std::cout << "4. Update Todo.\n";
  std::cout << "5. Delete Todo.\n";
  std::cout << "6. Exit\n";
}

int get_menu_choice() {
  int input;
  while (true) {
    std::cout << "Input what would you like to do?\n";
    std::cin >> input;
    if (std::cin.fail()) {
      invalid_input();
      continue;
    } else
      break;
  }
  return input;
}
int main() {
  while (true) {
    show_menu();

    int input = get_menu_choice();
    switch (input) {
    case 1:
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      add_todo();
      break;
    case 2:
      show_todo();
      break;
    case 3:
      mark_todo_done();
      break;
    case 4:
      update_todo();
      break;
    case 5:
      delete_todo();
      break;
    case 6:
      std::cout << "\n...Exiting...";
      exit(0);
    default:
      std::cout << "Enter numbers from 1-6\n";
    }
  }

  return 0;
}
