import pathlib, subprocess, sys, tempfile
compiler = pathlib.Path(sys.argv[1])
root = pathlib.Path(sys.argv[2])
with tempfile.TemporaryDirectory() as tmp:
    out = pathlib.Path(tmp) / "out"
    result = subprocess.run([str(compiler), str(root / "examples" / "gradient.bark"), "-o", str(out)], capture_output=True, text=True)
    assert result.returncode == 0, result.stderr
    vertex = (out / "vertex.glsl").read_text()
    fragment = (out / "fragment.glsl").read_text()
    assert "#version 330" in vertex and "gl_Position" in vertex
    assert "out vec2 uv;" in vertex and "in vec2 uv;" in fragment
    assert "fragColor = vec4(uv.x, uv.y, 0.35, 1.0);" in fragment
    bad = pathlib.Path(tmp) / "bad.bark"
    bad.write_text("vertex { gl_Position = ; } fragment { }")
    failed = subprocess.run([str(compiler), str(bad), "-o", str(out)], capture_output=True, text=True)
    assert failed.returncode != 0 and "Expected expression" in failed.stderr
print("Bark pipeline tests passed")
