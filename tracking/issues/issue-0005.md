Title: utils_math向量矩阵与地理转换
Status: Done
Owner: codex
Labels: utils
Priority: P1
DependsOn: issue-0003

## Summary
- 实现基础三维向量与3x3矩阵运算，包括加减、点乘、叉乘、缩放与单位化
- 提供WGS84参数下的ECEF与经纬高互转，以及ENU局部坐标旋转矩阵接口
- 为新接口补充CuTest覆盖极值、退化向量与赤道/两极等场景

## Context
- 开发计划M1阶段要求完成数学基础库支持，供后续几何、可见性模块复用
- 目前缺少统一的地理坐标转换实现，无法在core层实现卫星与飞行器姿态推导

## Acceptance Criteria
- include/公开数据结构具备Doxygen中文注释，函数接口输入输出校验完备
- 向量/矩阵运算对零向量、平行向量等退化情况给出明确结果
- LLA<->ECEF转换数值相互验证，误差不超过1e-4米；ENU旋转矩阵正交
- CuTest覆盖核心函数，所有单元测试全部通过

## Validation
- mkdir -p build && gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c Cutest/CuTest.c tests/*_test.c -o build/flyc_with_tests
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/*.c Cutest/CuTest.c -o build/tests && build/tests
- clang-format -i src/*.c include/*.h tests/*_test.c

## Notes
- 2025-09-16: 完成utils_math向量、矩阵与坐标转换实现，命令: gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc；gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/utils_config.c src/utils_time.c src/utils_math.c Cutest/CuTest.c -o build/tests && build/tests。
- 后续将以此库支撑geom模块的坐标转换实现
