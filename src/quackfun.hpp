/**
 * @file quackfun.cpp
 * This is where you will implement the required functions for the
 * stacks and queues portion of the lab.
 */

namespace QuackFun {

/**
 * Sums items in a stack.
 *
 * **Hint**: think recursively!
 *
 * @note You may modify the stack as long as you restore it to its original
 * values.
 *
 * @note You may use only two local variables of type T in your function.
 * Note that this function is templatized on the stack's type, so stacks of
 * objects overloading the + operator can be summed.
 *
 * @note We are using the Standard Template Library (STL) stack in this
 * problem. Its pop function works a bit differently from the stack we
 * built. Try searching for "stl stack" to learn how to use it.
 *
 * @param s A stack holding values to sum.
 * @return  The sum of all the elements in the stack, leaving the original
 *          stack in the same state (unchanged).
 */
template <typename T>
T sum(stack<T>& s)
{
    if (s.empty()) return T();

    T leftSum = s.top();
    s.pop();

    T rightSum = sum(s);

    s.push(leftSum);

    return leftSum + rightSum;
}

/**
 * Checks whether the given string (stored in a queue) has balanced brackets.
 * A string will consist of parentheses, curly/square brackets and other
 * characters. This function will return true if and only if the bracket
 * characters in the given string are balanced. For this to be true, all
 * brackets must be matched up correctly, with no extra, hanging, or unmatched
 * brackets. For example, the string "[hello=](){}" is balanced, "{()[{a}]}" is
 * balanced, "[})" is unbalanced, "][" is unbalanced, and "))))[cs225]" is
 * unbalanced.
 *
 * For this function, you may only create a single local variable of type
 * `stack<char>`! No other stack or queue local objects may be declared. Note
 * that you may still declare and use other local variables of primitive types.
 *
 * @param input The queue representation of a string to check for balanced brackets in
 * @return      Whether the input string had balanced brackets
 */
bool isBalanced(queue<char> input)
{
    stack<char> left;
    while (!input.empty()) {
        char in_char = input.front();
        input.pop();
        if (in_char == '[' || in_char == '{' || in_char == '(') {
            left.push(in_char);
        }
        // if (in_char == ']' || in_char == '}' || in_char == ')') {
        //     if (in_char != left.top()) return false;
        //     left.pop();
        // }
        if (in_char == ')') {
            if (left.empty() || left.top() != '(') return false;
            left.pop();
        } else if (in_char == ']') {
            if (left.empty() || left.top() != '[') return false;
            left.pop();
        }else if (in_char == '}') {
            if (left.empty() || left.top() != '{') return false;
            left.pop();
        }
    }
    return left.empty();
}

/**
 * Reverses even sized blocks of items in the queue. Blocks start at size
 * one and increase for each subsequent block.
 *
 * **Hint**: You'll want to make a local stack variable.
 *
 * @note Any "leftover" numbers should be handled as if their block was
 * complete.
 *
 * @note We are using the Standard Template Library (STL) queue in this
 * problem. Its pop function works a bit differently from the stack we
 * built. Try searching for "stl stack" to learn how to use it.
 *
 * @param q A queue of items to be scrambled
 */
template <typename T>
void scramble(queue<T>& q)
{
    stack<T> s;
    queue<T> q2;

    int block = 1;

    while (!q.empty()) {
        //init reversed block size
        int realBlock = block;
        if ((int)q.size() < block) realBlock = (int)q.size();

        // switch if block is even
        if (block % 2 == 0) {
            for (int i = 0; i < realBlock; ++i) {
                s.push(q.front());
                q.pop();
            }
            while (!s.empty()) {
                q2.push(s.top());
                s.pop();
            }
        }
        // switch if block is odd
        else {
            for (int i = 0; i < realBlock; ++i) {
                q2.push(q.front());
                q.pop();
            }
        }

        block++;
    }

    while (!q2.empty()) {
        q.push(q2.front());
        q2.pop();
    }
}
}
