# Overview
This program should ask the user random questions from a user-provided list of mathematical categories.
The user should be able to provide the category selection either through the use of commandline arguments,
or through the program directly. Category-less should be REJECTED by the program.

# Categories
Categories are organized into a hierarchy of "meta-categories" such as Arithmetic and Algebra,
and "categories" such as Addition and Subtraction. "meta-categories" should be treated as if they were aliases for
lists of categories, not as seperate categories in and of themselves. All categories should have ONE,
and only ONE, grouping meta-category. Users may provide meta-categories as their category selection.

# Questions
The questions asked to the user should be simple. After all, if we gave the user 1138421 * 2128931, they wouldn't be able to solve it!
They shouldn't be too simple, however, as then it wouldn't be good practice.

# Reading User Input
User input shall be read using the library `readline`, so that it is simple. Parsing shall follow whatever format the question
desires. After user input is read, it will be verified to determine if it matches the answer, and in the requested format.
