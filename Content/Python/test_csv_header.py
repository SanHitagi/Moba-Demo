"""ue_utils 的单元测试——不依赖 unreal，可以在 CI 的 ubuntu 环境跑。"""
import pytest

from ue_utils import validate_header, parse_effect_paths


def test_header_ok():
    """正常表头 → 无缺失"""
    assert validate_header(["ItemId", "DisplayName", "Price"]) == []


def test_header_missing_one():
    """漏了 DisplayName → 应该报出来"""
    assert validate_header(["ItemId", "Price"]) == ["DisplayName"]


def test_header_empty():
    """空表头 → 三个都算缺失"""
    assert validate_header([]) == ["ItemId", "DisplayName", "Price"]


def test_header_none():
    """None（文件为空）→ 三个都算缺失"""
    assert len(validate_header(None)) == 3


def test_header_extra_cols_ok():
    """多出来的列不算错"""
    assert validate_header(["ItemId", "DisplayName", "Price", "Icon", "StatEffects"]) == []


@pytest.mark.parametrize("cols,expected", [
    (["ItemId"], ["DisplayName", "Price"]),
    (["ItemId", "DisplayName"], ["Price"]),
    (["DisplayName", "Price"], ["ItemId"]),
])
def test_header_parametrized(cols, expected):
    """参数化：多组表头缺列的情况"""
    assert validate_header(cols) == expected


@pytest.mark.parametrize("raw,expected", [
    ("", []),
    ("   ", []),
    ("a", ["a"]),
    ("a;b", ["a", "b"]),
    ("a ; b ; ", ["a", "b"]),
    (";a;;b;", ["a", "b"]),
])
def test_parse_effect_paths(raw, expected):
    """GE 路径解析：处理分号、空白、空项"""
    assert parse_effect_paths(raw) == expected