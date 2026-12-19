"""Generate the S10-only C++ headers with the installed ROSIDL toolchain."""

import json
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

from rosidl_adapter import convert_to_idl
from rosidl_generator_cpp import generate_cpp


def generate(work, schema, templates, output, *messages):
    inputs = Path(schema)
    adapted = work / "idl"
    idls = []
    for name in messages:
        path = convert_to_idl(inputs, "drdds", Path(name), adapted)
        idls.append(f"{adapted}:{path.relative_to(adapted)}")

    # Reuse the native C++ templates. The installed drdds package supplies
    # all run-time type support, service bindings and type descriptions.
    arguments = work / "s10_headers.json"
    arguments.write_text(json.dumps({
        "package_name": "drdds",
        "idl_tuples": idls,
        "output_dir": output,
        "template_dir": templates,
        "target_dependencies": [str(inputs / name) for name in messages]
        + [str(path) for path in Path(templates).glob("*.em")]
        + [__file__],
    }))
    generate_cpp(str(arguments))


if __name__ == "__main__":
    # Keep disposable IDL and generator inputs out of the include tree.
    with TemporaryDirectory(prefix="headers-", dir=Path.cwd()) as scratch:
        generate(Path(scratch), *sys.argv[1:])
