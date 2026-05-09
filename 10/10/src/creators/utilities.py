# -*- coding: utf-8 -*-
class point(object):
    def __init__(self, x, y,z):
        self.x = x
        self.y = y
        self.z = z

def mask2str(mask):
    mask=2**(mask-1)
    return '[#'+('%x' % mask)+' ]'

def masks2str(masks):
    total = sum(2 **  (i-1) for i in masks)
    return '[#'+('%x' % total)+' ]'


def index_to_mask(indices):
 # 统一输入格式为列表
    if isinstance(indices, int):
        indices = [indices]
    # 计算最大段号
    max_index = max(indices)
    max_segment = max_index // 32
    # 用位图记录每个段中被选中的索引
    segments = [0] * (max_segment + 1)

    for idx in indices:
        segment_idx = idx // 32
        bit_pos = idx % 32
        segments[segment_idx] |= (1 << bit_pos)  # 使用位运算设置标志位
    # 转换为十六进制字符串
    hex_segments = []
    for seg_val in segments:
        if seg_val == 0:
            hex_str = '0'
        else:
            # 格式化为8字符十六进制（保持前导零）
            hex_str = '{:08X}'.format(seg_val).lstrip('0') or '0'
        hex_segments.append(hex_str)
    # 构造掩码字符串
    mask_str = '[#{}]'.format(' #'.join(hex_segments))
    return (mask_str,)

def line_intersection(p1, p2, p3, p4):
    # Calculate parameters for the first line: A1x + B1y = C1
    A1 = p2.y - p1.y
    B1 = p1.x - p2.x
    C1 = A1 * p1.x + B1 * p1.y

    # Calculate parameters for the second line: A2x + B2y = C2
    A2 = p4.y - p3.y
    B2 = p3.x - p4.x
    C2 = A2 * p3.x + B2 * p3.y

    # Calculate the determinant
    det = A1 * B2 - A2 * B1

    # If the determinant is 0, the lines are parallel or coincident
    if det == 0:
        return None  # No intersection or infinite intersections

    # Calculate the intersection point
    x = (B2 * C1 - B1 * C2) / float(det)
    y = (A1 * C2 - A2 * C1) / float(det)

    return point(x, y, 0)
