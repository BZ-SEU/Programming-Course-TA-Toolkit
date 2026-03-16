"""
HTML 差异高亮渲染模块

整体功能：
- 接收包含 diff 原始文本的 HTML 字符串，对其中的增删行、行号、特殊注释等进行正则匹配。
- 为不同类型的行（新增、删除、定位行、特殊评论等）添加特定的 CSS class，方便在邮件中以不同颜色/样式展示。
- 与 mail.differ 生成的差异结果配合使用，提升邮件中代码对比的可读性。

使用方法（示意）：
    from mail.tinter import tint_raw_block

    html_diff = generate_diff_html(...)
    html_colored = tint_raw_block(html_diff)
"""
import re


def tint_raw_block(html_text: str) -> str:
    html_text = re.sub(r"(^@@.+@@$)", r'<div class="line-loc">\1</div>', html_text, flags=re.M)
    html_text = re.sub(r"(^\+[^+].*?\n)", r'<div class="line-add">\1</div>', html_text, flags=re.M)
    html_text = re.sub(r"(^\-[^-].*?\n)", r'<div class="line-del">\1</div>', html_text, flags=re.M)
    html_text = re.sub(r"(// *!.*)", r'<span class="cmt-alert">\1</span>', html_text)
    html_text = re.sub(r"(// *\?.*)", r'<span class="cmt-query">\1</span>', html_text)
    html_text = re.sub(r"(// *\*.*)", r'<span class="cmt-emph">\1</span>', html_text)
    return html_text
