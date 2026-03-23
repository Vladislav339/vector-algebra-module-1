
import sys
import os

# Добавляем путь к папке build, где лежит скомпилированный модуль
build_path = os.path.abspath(os.path.join(os.path.dirname(__file__), 'build'))
sys.path.insert(0, build_path)

import lesson_10_5

def test_vector_functions():
    a = [1.0, 2.0, 3.0]
    b = [4.0, 5.0, 6.0]

    # сложение
    assert lesson_10_5.vector_add(a, b) == [5.0, 7.0, 9.0]
    # вычитание
    assert lesson_10_5.vector_sub(a, b) == [-3.0, -3.0, -3.0]
    # скалярное произведение
    assert abs(lesson_10_5.dot_product(a, b) - 32.0) < 1e-9

    print("All function tests passed!")

def test_vector3d():
    v = lesson_10_5.Vector3D(3.0, 4.0, 0.0)
    assert abs(v.length() - 5.0) < 1e-9

    v_norm = v.normalize()
    assert abs(v_norm.length() - 1.0) < 1e-9
    assert abs(v_norm.x - 0.6) < 1e-9
    assert abs(v_norm.y - 0.8) < 1e-9
    assert abs(v_norm.z - 0.0) < 1e-9

    # Проверка __repr__
    assert repr(v) == "<Vector3D(3.000000, 4.000000, 0.000000)>"

    print("All Vector3D tests passed!")

if __name__ == "__main__":
    test_vector_functions()
    test_vector3d()
    print("All tests passed successfully!")
