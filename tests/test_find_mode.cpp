#include "501-findMode.cpp"

#include <climits>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#define CHECK(condition) do { if (!(condition)) { \
    std::cerr << "Line " << __LINE__ << ": " << #condition << '\n'; \
    std::exit(EXIT_FAILURE); \
} } while (false)

static void expect(Solution &solution, TreeNode *root, const std::vector<int> &expected)
{
    CHECK(solution.findMode(root) == expected);
}

static void examples()
{
    TreeNode root(1);
    TreeNode duplicate(2);
    TreeNode second_duplicate(2);
    root.right = &duplicate;
    duplicate.left = &second_duplicate;

    Solution solution;
    expect(solution, &root, {2});
}

static void edges()
{
    Solution solution;
    expect(solution, nullptr, {});

    TreeNode leaf(INT_MIN);
    expect(solution, &leaf, {INT_MIN});

    TreeNode root(2);
    TreeNode left(1);
    TreeNode right(3);
    root.left = &left;
    root.right = &right;
    expect(solution, &root, {1, 2, 3});
}

static void reuse()
{
    TreeNode first_root(1);
    TreeNode first_duplicate(2);
    TreeNode second_duplicate(2);
    first_root.right = &first_duplicate;
    first_duplicate.left = &second_duplicate;

    TreeNode second_root(2);
    TreeNode second_left(1);
    TreeNode second_right(3);
    second_root.left = &second_left;
    second_root.right = &second_right;

    Solution solution;
    expect(solution, &first_root, {2});
    expect(solution, &second_root, {1, 2, 3});
    expect(solution, nullptr, {});
}

int main(int argc, char **argv)
{
    if (argc != 2) return EXIT_FAILURE;
    const std::string name(argv[1]);
    if (name == "examples") examples();
    else if (name == "edges") edges();
    else if (name == "reuse") reuse();
    else return EXIT_FAILURE;
    std::cout << name << ": passed\n";
}
