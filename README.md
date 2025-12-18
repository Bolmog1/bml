# BML

> BML is a **B**inary **M**arkup **L**anguage. It offers a binary alternative to JSON while adding new features.

## Features

### Nodes

BML offers new node types like:
- **BLOB** (Binary Large Object) to store and transport easily files up to 4GB.
- **COMMENT**
- Dedicated **FLOAT** from regular numbers

### JSON

BML is fully compatible with JSON and allows **two-way conversion** (thanks to the cJSON lib).

### Fast

BML is written in C, offering a fast parsing of `.bml` files.

### Size

While adding features to JSON, BML does not take more disk space than JSON. Depending on the content, BML is slightly better or slightly worse than unformatted JSON. And of course, BML is way more compact than formatted JSON.

### Tools

BML comes with tools like `echobml` to easily see the content of any `.bml`.
Also, `json2bml` and `bml2json` allow easy and fast conversion between formats.

### Integration

The lib can be easily integrated into any existing project.
