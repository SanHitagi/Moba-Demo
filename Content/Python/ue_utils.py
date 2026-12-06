"""纯逻辑工具函数——不依赖 unreal 模块，可以被 pytest 直接测试。"""

# 导入时必须存在的列
REQUIRED_COLUMNS = ["ItemId", "DisplayName", "Price"]


def validate_header(fieldnames, required=None):
    """校验 CSV 表头。

    返回缺失的列名列表；空列表表示通过。
    """
    required = required if required is not None else REQUIRED_COLUMNS
    if not fieldnames:
        return list(required)
    return [col for col in required if col not in fieldnames]


def parse_effect_paths(raw):
    """把 'a;b; c' 解析成 ['a', 'b', 'c']，忽略空白项。"""
    if not raw:
        return []
    return [p.strip() for p in raw.split(";") if p.strip()]


def build_effect_paths_from_row(row):
    """从一行 CSV 字典里取 StatEffects 字段并解析。"""
    return parse_effect_paths(row.get("StatEffects", ""))